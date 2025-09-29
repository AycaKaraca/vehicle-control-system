#include "telemetry.h"
#include <string.h>

static UART_HandleTypeDef* telemetry_uart;

// YENİ: DMA gönderiminin meşgul olup olmadığını takip etmek için bayrak.
// 'volatile' anahtar kelimesi, hem ana döngüde hem de kesme rutininde kullanıldığı için önemlidir.
static volatile bool is_tx_busy = false;

// ... TelemetryData_t ve FloatBytes union'ı aynı kalıyor ...
typedef struct {
    uint32_t timestamp_ms;
    float vehicle_speed;
    float battery_temp;
    float battery_voltage;
    float remaining_energy_wh;
} TelemetryData_t;

typedef union {
    float f;
    uint8_t b[4];
} FloatBytes;


// ... calculate_checksum fonksiyonu aynı kalıyor ...
static uint8_t calculate_checksum(const uint8_t* data, uint8_t len) {
    uint8_t crc = 0;
    for (uint8_t i = 0; i < len; i++) {
        crc += data[i];
    }
    return crc;
}


// Init fonksiyonu aynı kalıyor
void Telemetry_Init(UART_HandleTypeDef *huart) {
    telemetry_uart = huart;
    is_tx_busy = false; // Başlangıçta meşgul değil.
}

// GÖNDERME FONKSİYONU TAMAMEN YENİLENDİ
bool Telemetry_SendData(const VehicleData_t* data) {
    // Önceki gönderim hala devam ediyor mu? Ediyorsa, bu seferlik pas geç.
    if (is_tx_busy || telemetry_uart == NULL || data == NULL) {
        return false;
    }

    // Paket: 2(başlık) + 1(uzunluk) + 20(veri) + 1(sağlama toplamı) = 24 bayt
    // NOT: Bu buffer'ı 'static' yapmak önemlidir. Çünkü fonksiyon bittikten sonra bile
    // DMA'nın bu hafıza alanına erişmesi gerekir.
    static uint8_t tx_buffer[24];
    TelemetryData_t telemetry_data;
    FloatBytes f_bytes;

    // ... Veri hazırlama ve paket oluşturma kısmı tamamen aynı ...
    telemetry_data.timestamp_ms = HAL_GetTick();
    telemetry_data.vehicle_speed = (data->motor1_data.wheel_speed + data->motor2_data.wheel_speed) / 2.0f;
    telemetry_data.battery_temp = data->bms_data.pack_temperature;
    telemetry_data.battery_voltage = data->bms_data.total_voltage;
    telemetry_data.remaining_energy_wh =data->bms_data.soc;

    tx_buffer[0] = PACKET_HEADER_0;
    tx_buffer[1] = PACKET_HEADER_1;
    tx_buffer[2] = PAYLOAD_LENGTH;
    memcpy(&tx_buffer[3], &telemetry_data.timestamp_ms, sizeof(uint32_t));
    f_bytes.f = telemetry_data.vehicle_speed;
    memcpy(&tx_buffer[7], f_bytes.b, 4);
    f_bytes.f = telemetry_data.battery_temp;
    memcpy(&tx_buffer[11], f_bytes.b, 4);
    f_bytes.f = telemetry_data.battery_voltage;
    memcpy(&tx_buffer[15], f_bytes.b, 4);
    f_bytes.f = telemetry_data.remaining_energy_wh;
    memcpy(&tx_buffer[19], f_bytes.b, 4);
    tx_buffer[23] = calculate_checksum(&tx_buffer[3], PAYLOAD_LENGTH);

    // Bayrağı 'true' yap, çünkü gönderimi başlatıyoruz.
    is_tx_busy = true;

    // BLOKLAMAYAN GÖNDERİMİ BAŞLAT
    if (HAL_UART_Transmit_DMA(telemetry_uart, tx_buffer, sizeof(tx_buffer)) == HAL_OK) {
        // Komut başarıyla verildi, CPU artık serbest.
        return true;
    } else {
        // Bir hata oluştu, DMA başlatılamadı. Bayrağı geri çek.
        is_tx_busy = false;
        return false;
    }
}

/**
  * @brief  YENİ: UART DMA gönderimi tamamlandığında bu callback fonksiyonu çağrılır.
  * @param  huart: Kesmeyi başlatan UART handle'ı.
  * @retval None
  */
void Telemetry_TxCpltCallback(UART_HandleTypeDef *huart) {
    // Gönderim bitti, artık meşgul değiliz. Yeni bir gönderim yapılabilir.
    is_tx_busy = false;
}
