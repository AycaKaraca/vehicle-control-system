#ifndef __TELEMETRY_H
#define __TELEMETRY_H

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include "bms.h"
#include <stdbool.h>
#include "motor_driver.h"

#define TELEMETRY_UART_HANDLE  huart6

#define PACKET_HEADER_0 0xAB
#define PACKET_HEADER_1 0xCD
#define PAYLOAD_LENGTH  20 // 4(zaman) + 4(hız) + 4(temp) + 4(voltaj) + 4(enerji) = 20

typedef struct {
    BMS_Data_t bms_data;
    MotorData_t motor1_data;
    MotorData_t motor2_data;
} VehicleData_t;

void Telemetry_Init(UART_HandleTypeDef *huart);
void Telemetry_TxCpltCallback(UART_HandleTypeDef *huart);
bool Telemetry_SendData(const VehicleData_t* data);

#endif // __TELEMETRY_H
