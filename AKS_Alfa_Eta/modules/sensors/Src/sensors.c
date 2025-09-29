#include "sensors.h"

static SensorsFanCfg_t g_cfg;
static bool g_inited = false;
static bool g_on = false;
static uint32_t g_last_change = 0;

static inline void fan_hw_write(bool on)
{
    GPIO_PinState s = (g_cfg.active_high ? (on ? GPIO_PIN_SET : GPIO_PIN_RESET)
                                         : (on ? GPIO_PIN_RESET : GPIO_PIN_SET));
    HAL_GPIO_WritePin(g_cfg.port, g_cfg.pin, s);
}

static void enable_gpio_clock(GPIO_TypeDef* port)
{
#ifdef GPIOA
    if (port == GPIOA) { __HAL_RCC_GPIOA_CLK_ENABLE(); return; }
#endif
#ifdef GPIOB
    if (port == GPIOB) { __HAL_RCC_GPIOB_CLK_ENABLE(); return; }
#endif
#ifdef GPIOC
    if (port == GPIOC) { __HAL_RCC_GPIOC_CLK_ENABLE(); return; }
#endif
#ifdef GPIOD
    if (port == GPIOD) { __HAL_RCC_GPIOD_CLK_ENABLE(); return; }
#endif
#ifdef GPIOE
    if (port == GPIOE) { __HAL_RCC_GPIOE_CLK_ENABLE(); return; }
#endif
#ifdef GPIOF
    if (port == GPIOF) { __HAL_RCC_GPIOF_CLK_ENABLE(); return; }
#endif
#ifdef GPIOG
    if (port == GPIOG) { __HAL_RCC_GPIOG_CLK_ENABLE(); return; }
#endif
#ifdef GPIOH
    if (port == GPIOH) { __HAL_RCC_GPIOH_CLK_ENABLE(); return; }
#endif
}

void Sensors_Init(const SensorsFanCfg_t* cfg)
{
    g_cfg = *cfg;
    enable_gpio_clock(g_cfg.port);

    GPIO_InitTypeDef gi = {0};
    gi.Pin   = g_cfg.pin;
    gi.Mode  = GPIO_MODE_OUTPUT_PP;
    gi.Pull  = GPIO_NOPULL;
    gi.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(g_cfg.port, &gi);

    g_on = false;
    fan_hw_write(false);
    g_last_change = HAL_GetTick();
    g_inited = true;
}

void Sensors_ProcessTemp(float pack_temp)
{
    if (!g_inited) return;

    uint32_t now = HAL_GetTick();

    if (!g_on) {
        // Kapalı -> Aç?
        if (pack_temp >= g_cfg.t_on && (now - g_last_change) >= g_cfg.min_off_ms) {
            g_on = true;
            g_last_change = now;
            fan_hw_write(true);
        }
    } else {
        // Açık -> Kapat?
        if (pack_temp <= g_cfg.t_off && (now - g_last_change) >= g_cfg.min_on_ms) {
            g_on = false;
            g_last_change = now;
            fan_hw_write(false);
        }
    }
}

void Sensors_ProcessVehicle(const VehicleData_t* v)
{
    if (!v) return;
    Sensors_ProcessTemp(v->bms_data.pack_temperature);
}

void Sensors_ForceFan(bool on)
{
    if (!g_inited) return;
    g_on = on;
    g_last_change = HAL_GetTick();
    fan_hw_write(on);
}

bool Sensors_IsFanOn(void)
{
    return g_on;
}
