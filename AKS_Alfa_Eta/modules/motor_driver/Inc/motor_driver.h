#ifndef __MOTOR_DRIVER_H
#define __MOTOR_DRIVER_H

#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <stdint.h>

/* Paket formatı (toplam 4 bayt):
   [Start] [Speed_MSB] [Speed_LSB] [CRC]
   CRC = XOR(Speed_MSB, Speed_LSB)
*/
#define MOTOR_PACKET_LEN   4    // 1(Start) + 2(Data) + 1(CRC)
#define MOTOR_DATA_LEN     2    // 2 bayt hız

typedef struct {
    float wheel_speed;          // ham int16 hız -> float
} MotorData_t;

typedef struct {
    UART_HandleTypeDef* huart;  // bu sürücünün bağlı olduğu UART
    uint8_t  rx_buffer[8];      // 2 data + 1 crc için fazlasıyla yeter
    uint8_t  rx_index;          // 0: start bekleniyor; >0: paket toplama
    volatile bool     new_data_flag;
    volatile uint32_t last_valid_message_timestamp;
    MotorData_t motor_data;
    bool       communication_ok;
    uint8_t    data_start_byte; // beklenen start byte (örn. 0xC1 veya 0xC2)
} MotorDriver_t;

/* API */
void MotorDriver_Init(MotorDriver_t* driver, UART_HandleTypeDef* huart, uint8_t data_start);
void MotorDriver_Process(MotorDriver_t* driver);
bool MotorDriver_GetData(MotorDriver_t* driver, MotorData_t* data_out);
bool MotorDriver_IsCommunicationOK(MotorDriver_t* driver);
void MotorDriver_RxCallback(MotorDriver_t* driver, uint8_t received_byte);

#endif /* __MOTOR_DRIVER_H */
