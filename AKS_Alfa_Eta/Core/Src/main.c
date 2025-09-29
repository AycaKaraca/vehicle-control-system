/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bms.h"
#include "telemetry.h"
#include "motor_driver.h"
#include "sensors.h"
#include "dashboard_controls.h"
#include "geo_to_pixel.h"
#include "alarm.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;

UART_HandleTypeDef huart4;
UART_HandleTypeDef huart5;
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
UART_HandleTypeDef huart3;
UART_HandleTypeDef huart6;
DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart3_rx;
DMA_HandleTypeDef hdma_usart6_tx;

/* USER CODE BEGIN PV */
// Modül nesneleri
MotorDriver_t motor1;
MotorDriver_t motor2;
BMS_Data_t bms_data;

// Runtime variables representing vehicle data
int speed,
batteryValue,
powerKW,
packVoltage,
maxVoltage,
minVoltage,
batteryTemp;

NEX_State handbrake,
signalLeft ,
signalRight,
connWarn,
battWarn,
lights;

// Gear state (e.g., Drive, Neutral, Reverse)
NEX_Gears gear;

// Map offset and positioning data
MapOffset MapData;

// Structure to hold pointers to all runtime variables for dashboard communication
NEX_Data dashboardValues = {
     .speed 			=	&speed,
     .batteryValue		= 	&batteryValue,
     .powerKW 			= 	&powerKW,
     .packVoltage 		= 	&packVoltage,
     .maxVoltage 		= 	&maxVoltage,
     .minVoltage 		= 	&minVoltage,
     .batteryTemp 		= 	&batteryTemp,
	 .mapData 			=	&MapData,
     .gear 				= 	&gear,
     .handbrake 		= 	&handbrake,
     .signalLeft 		= 	&signalLeft,
     .signalRight 		= 	&signalRight,
     .connWarn 			= 	&connWarn,
     .battWarn 			= 	&battWarn,
     .lights 			= 	&lights
 };

// Telemetri veri yapısı
VehicleData_t g_vehicle_data;

// --- DMA Circular için bufferlar ---
//Kullanılmadı kodları yok .kullanılması daha sağlıklı
static uint8_t rx_byte_bms;     // USART1
static uint8_t rx_byte_motor1;  // USART2
static uint8_t rx_byte_motor2;  // USART3

static bool s_buzzer_on = false;      // defoult değer
#define BUZ_ON_TH   55.0f             // ≥ bu değerde: sürekli ON
#define BUZ_OFF_TH  50.0f             // ≤ bu değerde: tamamen OFF
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_UART4_Init(void);
static void MX_UART5_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_USART6_UART_Init(void);
static void MX_TIM1_Init(void);
/* USER CODE BEGIN PFP */
void NEX_Format(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_UART4_Init();
  MX_UART5_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_USART6_UART_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  BMS_Init(&huart1);
  NEX_Init(&huart4, &dashboardValues);
  Geo_To_Pixel_Init(&huart5, &MapData);
  // HAL_UART_Receive_DMA(&huart1, bms_dma_buffer, BMS_DMA_BUFFER_SIZE);
  HAL_UART_Receive_IT(&huart1, &rx_byte_bms, 1);

  MotorDriver_Init(&motor1, &huart2, 0xC1);
  // HAL_UART_Receive_DMA(&huart2, motor1_dma_buffer, MOTOR_DMA_BUFFER_SIZE);
  HAL_UART_Receive_IT(&huart2, &rx_byte_motor1, 1);

  MotorDriver_Init(&motor2, &huart3, 0xC2);
  // HAL_UART_Receive_DMA(&huart3, motor2_dma_buffer, MOTOR_DMA_BUFFER_SIZE);
  HAL_UART_Receive_IT(&huart3, &rx_byte_motor2, 1);

  Telemetry_Init(&huart6);

  NEX_Init(&huart4, &dashboardValues);


  BMS_Process();
  BMS_GetData(&bms_data);

  g_vehicle_data.bms_data = bms_data;

  MotorDriver_Process(&motor1);
  MotorDriver_Process(&motor2);
  MotorDriver_GetData(&motor1, &g_vehicle_data.motor1_data);
  MotorDriver_GetData(&motor2, &g_vehicle_data.motor2_data);


  HAL_TIM_Base_Start_IT(&htim1);

  // Fan eşiği ve minimum açık/kapalı süreleri // Bms fanları için ayarlı
  SensorsFanCfg_t fan_cfg = {
      .port        = GPIOB,
      .pin         = GPIO_PIN_1,   // PB1
      .active_high = false,        // LOW-trigger röle için false
      .t_on        = 45.0f,
      .t_off       = 40.0f,
      .min_on_ms   = 5000,
      .min_off_ms  = 5000
  };
  Sensors_Init(&fan_cfg);


  Alarm_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
   while (1)
     {
         // önce bms ve motor sürücüler çalışır
         BMS_Process();
         MotorDriver_Process(&motor1);
         MotorDriver_Process(&motor2);

         // Global veri yapısını güncelle //bu veri yapısı telemetride kullanılacağı için sürekli güncellenmeli
         BMS_GetData(&bms_data);

         // 2) Telemetri ve ekran için motor sürücü verileri kopyalanır
         g_vehicle_data.bms_data = bms_data;
         MotorDriver_GetData(&motor1, &g_vehicle_data.motor1_data);
         MotorDriver_GetData(&motor2, &g_vehicle_data.motor2_data);

         Sensors_ProcessVehicle(&g_vehicle_data);

         float tC = g_vehicle_data.bms_data.pack_temperature;

         if (!s_buzzer_on && tC >= BUZ_ON_TH) {
             Alarm_Set(true);          // sesli uyarı için röleyi çek
             s_buzzer_on = true;
         }
         else if (s_buzzer_on && tC <= BUZ_OFF_TH) {
             Alarm_Set(false);         // tamamen kapat
             s_buzzer_on = false;
         }
         // Update map coordinates and calculate pixel position

         Geo_To_Pixel_Run_Pipeline();

         // Send updated values to the Nextion display
         NEX_Format();
         NEX_Refresh();

         // CPU’yu yormamak için küçük gecikme
         HAL_Delay(5);
     }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief UART4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART4_Init(void)
{

  /* USER CODE BEGIN UART4_Init 0 */

  /* USER CODE END UART4_Init 0 */

  /* USER CODE BEGIN UART4_Init 1 */

  /* USER CODE END UART4_Init 1 */
  huart4.Instance = UART4;
  huart4.Init.BaudRate = 115200;
  huart4.Init.WordLength = UART_WORDLENGTH_8B;
  huart4.Init.StopBits = UART_STOPBITS_1;
  huart4.Init.Parity = UART_PARITY_NONE;
  huart4.Init.Mode = UART_MODE_TX_RX;
  huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart4.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART4_Init 2 */

  /* USER CODE END UART4_Init 2 */

}

/**
  * @brief UART5 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART5_Init(void)
{

  /* USER CODE BEGIN UART5_Init 0 */

  /* USER CODE END UART5_Init 0 */

  /* USER CODE BEGIN UART5_Init 1 */

  /* USER CODE END UART5_Init 1 */
  huart5.Instance = UART5;
  huart5.Init.BaudRate = 115200;
  huart5.Init.WordLength = UART_WORDLENGTH_8B;
  huart5.Init.StopBits = UART_STOPBITS_1;
  huart5.Init.Parity = UART_PARITY_NONE;
  huart5.Init.Mode = UART_MODE_TX_RX;
  huart5.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart5.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart5) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART5_Init 2 */

  /* USER CODE END UART5_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief USART6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART6_UART_Init(void)
{

  /* USER CODE BEGIN USART6_Init 0 */

  /* USER CODE END USART6_Init 0 */

  /* USER CODE BEGIN USART6_Init 1 */

  /* USER CODE END USART6_Init 1 */
  huart6.Instance = USART6;
  huart6.Init.BaudRate = 115200;
  huart6.Init.WordLength = UART_WORDLENGTH_8B;
  huart6.Init.StopBits = UART_STOPBITS_1;
  huart6.Init.Parity = UART_PARITY_NONE;
  huart6.Init.Mode = UART_MODE_TX;
  huart6.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart6.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart6) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART6_Init 2 */

  /* USER CODE END USART6_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA2_CLK_ENABLE();
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);
  /* DMA1_Stream5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);
  /* DMA2_Stream2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);
  /* DMA2_Stream6_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA2_Stream6_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream6_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, BUZZER_EN_Pin|GPIO_PIN_1, GPIO_PIN_RESET);

  /*Configure GPIO pins : BUZZER_EN_Pin PB1 */
  GPIO_InitStruct.Pin = BUZZER_EN_Pin|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/**
  * @brief  UART Veri Alımı Tamamlanma Callback'i
  * @note   Tüm UART'lardan gelen veriler bu tek fonksiyonda yönetilir.
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {                 // BMS
        BMS_RxCallback(rx_byte_bms);
        HAL_UART_Receive_IT(&huart1, &rx_byte_bms, 1);
    }
    else if (huart->Instance == USART2) {            // Motor 1
        MotorDriver_RxCallback(&motor1, rx_byte_motor1);
        HAL_UART_Receive_IT(&huart2, &rx_byte_motor1, 1);
    }
    else if (huart->Instance == USART3) {            // Motor 2
        MotorDriver_RxCallback(&motor2, rx_byte_motor2);
        HAL_UART_Receive_IT(&huart3, &rx_byte_motor2, 1);
    }
}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (__HAL_UART_GET_FLAG(huart, UART_FLAG_ORE)) {
        __HAL_UART_CLEAR_OREFLAG(huart);
    }
    if (huart->Instance == USART1)
        HAL_UART_Receive_IT(&huart1, &rx_byte_bms, 1);
    else if (huart->Instance == USART2)
        HAL_UART_Receive_IT(&huart2, &rx_byte_motor1, 1);
    else if (huart->Instance == USART3)
        HAL_UART_Receive_IT(&huart3, &rx_byte_motor2, 1);
}

/**
  * @brief  YENİ FONKSİYON: UART Veri Gönderimi Tamamlanma Callback'i
  * @note   DMA gönderimi bittiğinde bu fonksiyon otomatik olarak çağrılır.
  */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    // Gönderimi tamamlanan UART, telemetri UART'ı mı? (USART6)
    if (huart->Instance == USART6)
    {
        // Telemetri modülüne gönderimin bittiğini haber ver.
        // Bu, telemetry.c içindeki 'is_tx_busy' bayrağını false yapacak.
        Telemetry_TxCpltCallback(huart);
    }
}


/**
  * @brief  Timer Periyot Tamamlanma Callback'i
  * @note   Telemetri verisini periyodik olarak göndermeyi tetikler.
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        Telemetry_SendData(&g_vehicle_data); // DMA ile telemetri gönderimi
    }
}

void NEX_Format(void) //ekran verilerinin tipleri farklı olduğu için burada ayrı bir fonksiyon ile dönüşüm yapıyoruz
{
	speed = (int)((motor1.motor_data.wheel_speed + motor2.motor_data.wheel_speed)/ 2);
	batteryValue = (int)(bms_data.soc);
	powerKW = 0;
	packVoltage = (int)(bms_data.total_voltage*100);
	maxVoltage = (int)(bms_data.max_cell_voltage*100);
	minVoltage = (int)(bms_data.min_cell_voltage*100);
	batteryTemp = (int)(bms_data.pack_temperature*100);
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
