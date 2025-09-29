#ifndef ALARM_H
#define ALARM_H

#include "stm32f4xx_hal.h"
#include <stdbool.h>

/* === Donanım ayarları ===
   LOW-trigger röle kartı (giriş LOW → röle çeker) kullanıyorsan 0 yap.
   HIGH-trigger kartta 1 bırak. (low-side MOSFET yerine röle kullandığını belirtmiştin)
*/
#ifndef ALARM_ACTIVE_HIGH
#define ALARM_ACTIVE_HIGH  0   // çoğu röle kartı LOW-trigger olduğu için 0 öneriyorum
#endif

/* === Bip paterni (timed mode için, istersen kullanmazsın) === */
#ifndef ALARM_BEEP_ON_MS
#define ALARM_BEEP_ON_MS   200u
#endif
#ifndef ALARM_BEEP_OFF_MS
#define ALARM_BEEP_OFF_MS  200u
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Ortak ömür yönetimi */
void  Alarm_Init(void);                    // Güvenli kapalı başlatır

/* --- SÜREKLİ (CONTINUOUS) MOD ---
   Eşik üstünde "hep çalışsın" gereksinimi için bunları kullan.
   Alarm_Set(true)  -> sürekli ON
   Alarm_Set(false) -> tamamen OFF
*/
void  Alarm_Set(bool on);
bool  Alarm_IsOn(void);

/* --- ZAMANLI BİP MODU (opsiyonel) ---
   İstersen mevcut bip-bip davranışını da çağırabilirsin.
   Bu moddayken Alarm_Process() döngüde çağrılmalı.
*/
void  Alarm_StartTimed(uint32_t total_ms);
void  Alarm_Stop(void);
bool  Alarm_IsActive(void);
void  Alarm_Process(void);

#ifdef __cplusplus
}
#endif
#endif /* ALARM_H */
