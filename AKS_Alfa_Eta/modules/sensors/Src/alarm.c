#include "alarm.h"
#include "main.h"   // BUZZER_EN_GPIO_Port / BUZZER_EN_Pin

/* Dahili durumlar */
static bool     s_active     = false;   // timed mode aktif mi?
static bool     s_on         = false;   // pin seviyesi (HW)
static uint32_t s_startMs    = 0;
static uint32_t s_lastToggle = 0;
static uint32_t s_totalMs    = 0;

/* Donanım pinine yazma (röle tetik polaritesi) */
static inline void alarm_hw_write(bool on)
{
#if ALARM_ACTIVE_HIGH
    HAL_GPIO_WritePin(BUZZER_EN_GPIO_Port, BUZZER_EN_Pin,
                      on ? GPIO_PIN_SET : GPIO_PIN_RESET);
#else
    HAL_GPIO_WritePin(BUZZER_EN_GPIO_Port, BUZZER_EN_Pin,
                      on ? GPIO_PIN_RESET : GPIO_PIN_SET);
#endif
}

/* ===== Ortak ömür yönetimi ===== */
void Alarm_Init(void)
{
    s_active = false;
    s_on     = false;
    alarm_hw_write(false);
    s_startMs    = HAL_GetTick();
    s_lastToggle = s_startMs;
    s_totalMs    = 0;
}

/* ===== SÜREKLİ (CONTINUOUS) MOD ===== */
void Alarm_Set(bool on)
{
    // Timed mod varsa iptal et
    s_active = false;

    // Yalnızca değişiklik varsa yaz: gereksiz röle tıklamasını azaltır
    if (s_on != on) {
        s_on = on;
        alarm_hw_write(s_on);
    }
}

bool Alarm_IsOn(void)
{
    return s_on && !s_active;  // sadece continuous ON ise true döner
}

/* ===== ZAMANLI BİP MODU (opsiyonel) ===== */
void Alarm_StartTimed(uint32_t total_ms)
{
    if (total_ms == 0u) { Alarm_Stop(); return; }

    s_totalMs    = total_ms;
    s_startMs    = HAL_GetTick();
    s_lastToggle = s_startMs;
    s_active     = true;

    // İlk anda açık
    s_on = true;
    alarm_hw_write(true);
}

void Alarm_Stop(void)
{
    s_active = false;
    s_on     = false;
    alarm_hw_write(false);
}

bool Alarm_IsActive(void)
{
    return s_active;
}

void Alarm_Process(void)
{
    if (!s_active) return;    // continuous modda çalışmaz

    uint32_t now = HAL_GetTick();

    // Süre doldu mu?
    if ((now - s_startMs) >= s_totalMs)
    {
        Alarm_Stop();
        return;
    }

    // Bip-bip: ON süresi ALARM_BEEP_ON_MS, OFF süresi ALARM_BEEP_OFF_MS
    const uint32_t slot = s_on ? (uint32_t)ALARM_BEEP_ON_MS
                               : (uint32_t)ALARM_BEEP_OFF_MS;

    if ((now - s_lastToggle) >= slot)
    {
        s_on = !s_on;
        alarm_hw_write(s_on);
        s_lastToggle = now;
    }
}
