#ifndef SENSORS_H
#define SENSORS_H

#include "stm32f4xx_hal.h"
#include <stdbool.h>

// İstersen VehicleData_t ile beslemek için:
#include "telemetry.h"   // VehicleData_t kullanacaksan gerekli. İstemezsen bu include'u ve ilgili fonksiyonu kaldır.

typedef struct {
    GPIO_TypeDef* port;     // Ör: GPIOB
    uint16_t      pin;      // Ör: GPIO_PIN_0
    bool          active_high;   // Low-side N-MOSFET için genelde true
    float         t_on;     // Açma eşiği (°C)
    float         t_off;    // Kapama eşiği (°C)
    uint32_t      min_on_ms;   // En az açık kalma (ms)
    uint32_t      min_off_ms;  // En az kapalı kalma (ms)
} SensorsFanCfg_t;

void Sensors_Init(const SensorsFanCfg_t* cfg);
void Sensors_ProcessTemp(float pack_temp);
void Sensors_ProcessVehicle(const VehicleData_t* v); // VehicleData_t kullanıyorsan
void Sensors_ForceFan(bool on);
bool Sensors_IsFanOn(void);

#endif /* SENSORS_H */
