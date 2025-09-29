#include "motor_driver.h"
#include <string.h>

/* Basit XOR checksum */
static uint8_t calculate_checksum(const uint8_t* data, uint8_t len) {
    uint8_t crc = 0;
    for (uint8_t i = 0; i < len; i++) crc ^= data[i];
    return crc;
}

/* 2 baytlık hızı (MSB, LSB) signed 16-bit olarak yorumla */
static void parse_motor_packet(MotorDriver_t* driver) {
    int16_t raw_speed = (int16_t)((driver->rx_buffer[0] << 8) | driver->rx_buffer[1]);
    driver->motor_data.wheel_speed = (float)raw_speed;
}

void MotorDriver_Init(MotorDriver_t* driver, UART_HandleTypeDef* huart, uint8_t data_start) {
    driver->huart = huart;
    driver->data_start_byte = data_start;
    driver->rx_index = 0;
    driver->new_data_flag = false;
    driver->communication_ok = false;
    driver->last_valid_message_timestamp = HAL_GetTick();
    memset(&driver->motor_data, 0, sizeof(MotorData_t));
}

/* Ana döngüde çağrılır: paket tamamlandıysa parse eder, timeout kontrolü yapar */
void MotorDriver_Process(MotorDriver_t* driver) {
    if (driver->new_data_flag) {
        driver->new_data_flag = false;

        /* Paket: rx_buffer[0..1] = data, rx_buffer[2] = crc */
        uint8_t rx_crc = driver->rx_buffer[MOTOR_DATA_LEN];         // index 2
        uint8_t calc   = calculate_checksum(driver->rx_buffer, MOTOR_DATA_LEN);

        if (rx_crc == calc) {
            parse_motor_packet(driver);
            driver->last_valid_message_timestamp = HAL_GetTick();
            driver->communication_ok = true;
        } else {
            /* İstersen CRC hata sayacı ekleyebilirsin */
        }
    }

    /* 500 ms içinde geçerli paket gelmezse bağlantıyı düşür */
    if ((HAL_GetTick() - driver->last_valid_message_timestamp) > 500U) {
        driver->communication_ok = false;
    }
}

bool MotorDriver_GetData(MotorDriver_t* driver, MotorData_t* data_out) {
    if (driver->communication_ok) {
        memcpy(data_out, &driver->motor_data, sizeof(MotorData_t));
        return true;
    }
    return false;
}

bool MotorDriver_IsCommunicationOK(MotorDriver_t* driver) {
    return driver->communication_ok;
}

/* USART Rx IT callback’inden byte byte çağrılır.
   Paket tamamlanınca new_data_flag = true yapılır. */
void MotorDriver_RxCallback(MotorDriver_t* driver, uint8_t received_byte) {
    if (driver->rx_index == 0) {
        /* Start byte bekleniyor */
        if (received_byte == driver->data_start_byte) {
            driver->rx_index = 1;   // data toplamaya başla
        }
        /* aksi halde 0'da kal */
    } else {
        /* Start sonrası gelen baytları sırayla topla:
           rx_index-1 => [0]=MSB, [1]=LSB, [2]=CRC */
        driver->rx_buffer[driver->rx_index - 1] = received_byte;
        driver->rx_index++;

        /* 1(Start) + 2(Data) + 1(CRC) = 4 bayt olduğunda paket tamam */
        if (driver->rx_index >= MOTOR_PACKET_LEN) {
            driver->new_data_flag = true;
            driver->rx_index = 0;   // yeni paket için başa dön
        }
    }
}
