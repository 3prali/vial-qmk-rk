// Copyright 2024 SDK (@sdk66)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "wls/wls.h"

#ifdef WIRELESS_ENABLE
#    include "wireless.h"
#    include "usb_main.h"
#    include "lowpower.h"
#endif

typedef union {
    uint32_t raw;
    struct {
        uint8_t flag : 1;
        uint8_t devs : 3;
        uint8_t last_btdevs : 3;
    };
} confinfo_t;

static confinfo_t confinfo;

typedef struct {
    bool active;
    uint32_t timer;
    uint32_t interval;
    uint32_t times;
    uint8_t index;
    RGB rgb;
} hs_rgb_indicator_t;

static hs_rgb_indicator_t hs_rgb_indicators[HS_RGB_INDICATOR_COUNT];
static uint32_t post_init_timer = 0x00;
static bool inqbat_flag         = false;
static bool charging_state      = false;
static bool bat_full_flag       = false;
bool lower_sleep                = false;

static void eeconfig_confinfo_update(uint32_t raw) {
    eeconfig_update_kb(raw);
}

static uint32_t eeconfig_confinfo_read(void) {
    return eeconfig_read_kb();
}

static void eeconfig_confinfo_default(void) {
    confinfo.flag        = true;
    confinfo.devs        = DEVS_USB;
    confinfo.last_btdevs = DEVS_BT1;
    eeconfig_confinfo_update(confinfo.raw);
}

static void eeconfig_confinfo_init(void) {
    confinfo.raw = eeconfig_confinfo_read();
    if (!confinfo.flag) {
        eeconfig_confinfo_default();
    }
}

void eeconfig_init_kb(void) {
    eeconfig_confinfo_default();
    eeconfig_init_user();
}

void keyboard_pre_init_kb(void) {
#ifdef LED_POWER_EN_PIN
    gpio_set_pin_output(LED_POWER_EN_PIN);
    gpio_write_pin_high(LED_POWER_EN_PIN);
#endif
#ifdef ENCODER_COMMON_PIN
    gpio_set_pin_output(ENCODER_COMMON_PIN);
    gpio_write_pin_low(ENCODER_COMMON_PIN);
#endif
    keyboard_pre_init_user();
}

void keyboard_post_init_kb(void) {
    eeconfig_confinfo_init();

#ifdef LED_POWER_EN_PIN
    gpio_set_pin_output(LED_POWER_EN_PIN);
    gpio_write_pin_high(LED_POWER_EN_PIN);
#endif

#ifdef HS_LED_BOOSTING_PIN
    gpio_set_pin_output(HS_LED_BOOSTING_PIN);
    gpio_write_pin_high(HS_LED_BOOSTING_PIN);
#endif

#ifdef HS_BT_DEF_PIN
    setPinInputHigh(HS_BT_DEF_PIN);
#endif

#ifdef HS_2G4_DEF_PIN
    setPinInputHigh(HS_2G4_DEF_PIN);
#endif

#ifdef USB_POWER_EN_PIN
    gpio_write_pin_low(USB_POWER_EN_PIN);
    gpio_set_pin_output(USB_POWER_EN_PIN);
#endif

#ifdef HS_BAT_CABLE_PIN
    setPinInput(HS_BAT_CABLE_PIN);
#endif

#ifdef BAT_FULL_PIN
    setPinInputHigh(BAT_FULL_PIN);
#endif

#ifdef HS_CAPS_LED_PIN
    gpio_set_pin_output(HS_CAPS_LED_PIN);
    gpio_write_pin_high(HS_CAPS_LED_PIN);
#endif

#ifdef WIRELESS_ENABLE
    wireless_init();
    post_init_timer = timer_read32();
#endif

    keyboard_post_init_user();
}

#ifdef RGB_MATRIX_ENABLE
static void rgb_matrix_hs_indicator_set(uint8_t index, RGB rgb, uint32_t interval, uint8_t times) {
    if (index >= HS_RGB_INDICATOR_COUNT) {
        return;
    }
    hs_rgb_indicators[index].active   = true;
    hs_rgb_indicators[index].timer    = timer_read32();
    hs_rgb_indicators[index].interval = interval;
    hs_rgb_indicators[index].times    = times * 2;
    hs_rgb_indicators[index].index    = index;
    hs_rgb_indicators[index].rgb      = rgb;
}

static void rgb_matrix_hs_indicator(void) {
    for (uint8_t i = 0; i < HS_RGB_INDICATOR_COUNT; i++) {
        if (!hs_rgb_indicators[i].active) {
            continue;
        }
        if (hs_rgb_indicators[i].times == 0) {
            hs_rgb_indicators[i].active = false;
            continue;
        }
        if ((hs_rgb_indicators[i].times % 2) == 0) {
            rgb_matrix_set_color(hs_rgb_indicators[i].index, hs_rgb_indicators[i].rgb.r, hs_rgb_indicators[i].rgb.g, hs_rgb_indicators[i].rgb.b);
        } else {
            rgb_matrix_set_color(hs_rgb_indicators[i].index, 0, 0, 0);
        }
        if (timer_elapsed32(hs_rgb_indicators[i].timer) >= hs_rgb_indicators[i].interval) {
            hs_rgb_indicators[i].timer = timer_read32();
            hs_rgb_indicators[i].times--;
        }
    }
}

bool rgb_matrix_indicators_advanced_kb(uint8_t led_min, uint8_t led_max) {
    if (!rgb_matrix_indicators_advanced_user(led_min, led_max)) {
        return false;
    }

    if (keymap_config.no_gui) {
        rgb_matrix_set_color(HS_RGB_INDEX_WIN_LOCK, RGB_WHITE);
    }

#    ifdef WIRELESS_ENABLE
    if (inqbat_flag) {
        const uint8_t bat_index_map[10] = RGB_MATRIX_BAT_INDEX_MAP;
        uint8_t bat_val                 = *md_getp_bat();
        uint8_t led_count               = (bat_val + 9) / 10;
        if (led_count > 10) {
            led_count = 10;
        }
        RGB bat_color = (bat_val <= BATTERY_CAPACITY_LOW) ? (RGB){RGB_RED} : (RGB){RGB_GREEN};
        for (uint8_t i = 0; i < 10; i++) {
            if (i < led_count) {
                rgb_matrix_set_color(bat_index_map[i], bat_color.r, bat_color.g, bat_color.b);
            } else {
                rgb_matrix_set_color(bat_index_map[i], 0, 0, 0);
            }
        }
    }

    if (wireless_get_current_devs() != DEVS_USB && !charging_state) {
        if (*md_getp_bat() <= BATTERY_CAPACITY_LOW) {
            if ((timer_read32() % 500) < 250) {
                rgb_matrix_set_color(HS_MATRIX_BLINK_INDEX_BAT, RGB_RED);
            } else {
                rgb_matrix_set_color(HS_MATRIX_BLINK_INDEX_BAT, 0, 0, 0);
            }
        }
    }
    if (wireless_get_current_devs() != DEVS_USB && *md_getp_state() == MD_STATE_CONNECTED) {
        hs_rgb_indicators[HS_RGB_BLINK_INDEX_BT1].active = false;
        hs_rgb_indicators[HS_RGB_BLINK_INDEX_BT2].active = false;
        hs_rgb_indicators[HS_RGB_BLINK_INDEX_BT3].active = false;
        hs_rgb_indicators[HS_RGB_BLINK_INDEX_2G4].active = false;
    }
#    endif

    rgb_matrix_hs_indicator();
    return true;
}
#endif

#ifdef WIRELESS_ENABLE
void usb_power_connect(void) {
#    ifdef USB_POWER_EN_PIN
    gpio_write_pin_low(USB_POWER_EN_PIN);
#    endif
}

void usb_power_disconnect(void) {
#    ifdef USB_POWER_EN_PIN
    gpio_write_pin_high(USB_POWER_EN_PIN);
#    endif
}

void suspend_power_down_kb(void) {
#    ifdef LED_POWER_EN_PIN
    gpio_write_pin_low(LED_POWER_EN_PIN);
#    endif
    suspend_power_down_user();
}

void suspend_wakeup_init_kb(void) {
#    ifdef LED_POWER_EN_PIN
    gpio_write_pin_high(LED_POWER_EN_PIN);
#    endif
#    ifdef ENCODER_COMMON_PIN
    gpio_set_pin_output(ENCODER_COMMON_PIN);
    gpio_write_pin_low(ENCODER_COMMON_PIN);
#    endif
    wireless_devs_change(wireless_get_current_devs(), wireless_get_current_devs(), false);
    suspend_wakeup_init_user();
    hs_rgb_blink_set_timer(timer_read32());
}

bool lpwr_is_allow_timeout_hook(void) {
    return (wireless_get_current_devs() != DEVS_USB);
}

void wireless_devs_change_kb(uint8_t old_devs, uint8_t new_devs, bool reset) {
    bool is_bt = (new_devs >= DEVS_BT1 && new_devs <= DEVS_BT3);

    if (confinfo.devs != new_devs) {
        confinfo.devs = new_devs;
        if (is_bt) {
            confinfo.last_btdevs = new_devs;
        }
        eeconfig_confinfo_update(confinfo.raw);
    }

#    ifdef RGB_MATRIX_ENABLE
    uint8_t index     = HS_RGB_BLINK_INDEX_USB;
    RGB color         = {HS_LBACK_COLOR_USB};
    uint32_t interval = 200;
    uint8_t times     = 3;

    switch (new_devs) {
        case DEVS_BT1:
            index = HS_RGB_BLINK_INDEX_BT1;
            color = reset ? (RGB){HS_PAIR_COLOR_BT1} : (RGB){HS_LBACK_COLOR_BT1};
            break;
        case DEVS_BT2:
            index = HS_RGB_BLINK_INDEX_BT2;
            color = reset ? (RGB){HS_PAIR_COLOR_BT2} : (RGB){HS_LBACK_COLOR_BT2};
            break;
        case DEVS_BT3:
            index = HS_RGB_BLINK_INDEX_BT3;
            color = reset ? (RGB){HS_PAIR_COLOR_BT3} : (RGB){HS_LBACK_COLOR_BT3};
            break;
        case DEVS_2G4:
            index = HS_RGB_BLINK_INDEX_2G4;
            color = reset ? (RGB){HS_PAIR_COLOR_2G4} : (RGB){HS_LBACK_COLOR_2G4};
            break;
        case DEVS_USB:
        default:
            index = HS_RGB_BLINK_INDEX_USB;
            color = (RGB){HS_LBACK_COLOR_USB};
            break;
    }

    if (reset) {
        interval = 120;
        times    = 25;
    } else if (*md_getp_state() == MD_STATE_DISCONNECTED && new_devs != DEVS_USB) {
        interval = 350;
        times    = 10;
    }

    rgb_matrix_hs_indicator_set(index, color, interval, times);
#    endif
}

void wireless_post_task(void) {
    if (post_init_timer && timer_elapsed32(post_init_timer) >= 100) {
        md_send_devctrl(MD_SND_CMD_DEVCTRL_FW_VERSION);
        md_send_devctrl(MD_SND_CMD_DEVCTRL_SLEEP_BT_EN);
        md_send_devctrl(MD_SND_CMD_DEVCTRL_SLEEP_2G4_EN);
        uint8_t mode = confinfo.devs;
        if (!hs_modeio_detection(true, &mode, confinfo.last_btdevs)) {
            wireless_devs_change(!confinfo.devs, confinfo.devs, false);
        }
        post_init_timer = 0x00;
    }

#    ifdef HS_BAT_CABLE_PIN
    charging_state = (readPin(HS_BAT_CABLE_PIN) == 1);
#    endif
#    ifdef BAT_FULL_PIN
    bat_full_flag = (readPin(BAT_FULL_PIN) == BAT_FULL_STATE);
#    endif

#    ifdef HS_CAPS_LED_PIN
    bool caps_led_on = host_keyboard_led_state().caps_lock
#        ifdef RGB_MATRIX_ENABLE
                       && rgb_matrix_is_enabled()
#        endif
        ;
    gpio_write_pin(HS_CAPS_LED_PIN, caps_led_on ? 0 : 1);
#    endif

    hs_mode_scan(false, confinfo.devs, confinfo.last_btdevs);
}

static uint32_t wls_process_long_press(uint32_t trigger_time, void *cb_arg) {
    uint16_t keycode = *((uint16_t *)cb_arg);

    switch (keycode) {
        case KC_BT1: {
            uint8_t mode = confinfo.devs;
            hs_modeio_detection(true, &mode, confinfo.last_btdevs);
            if ((mode == hs_bt) || (mode == hs_wireless) || (mode == hs_none)) {
                wireless_devs_change(wireless_get_current_devs(), DEVS_BT1, true);
            }
        } break;
        case KC_BT2: {
            uint8_t mode = confinfo.devs;
            hs_modeio_detection(true, &mode, confinfo.last_btdevs);
            if ((mode == hs_bt) || (mode == hs_wireless) || (mode == hs_none)) {
                wireless_devs_change(wireless_get_current_devs(), DEVS_BT2, true);
            }
        } break;
        case KC_BT3: {
            uint8_t mode = confinfo.devs;
            hs_modeio_detection(true, &mode, confinfo.last_btdevs);
            if ((mode == hs_bt) || (mode == hs_wireless) || (mode == hs_none)) {
                wireless_devs_change(wireless_get_current_devs(), DEVS_BT3, true);
            }
        } break;
        case KC_2G4: {
            uint8_t mode = confinfo.devs;
            hs_modeio_detection(true, &mode, confinfo.last_btdevs);
            if ((mode == hs_2g4) || (mode == hs_wireless) || (mode == hs_none)) {
                wireless_devs_change(wireless_get_current_devs(), DEVS_2G4, true);
            }
        } break;
        default:
            break;
    }

    return 0;
}

static bool process_record_wls(uint16_t keycode, keyrecord_t *record) {
    static uint16_t keycode_shadow                     = 0x00;
    static deferred_token wls_process_long_press_token = INVALID_DEFERRED_TOKEN;

#    ifndef WLS_KEYCODE_PAIR_TIME
#        define WLS_KEYCODE_PAIR_TIME 3000
#    endif

#    define WLS_KEYCODE_EXEC(wls_dev)                                                                                          \
        do {                                                                                                                   \
            if (record->event.pressed) {                                                                                       \
                keycode_shadow = keycode;                                                                                      \
                if (wireless_get_current_devs() != wls_dev) {                                                                  \
                    wireless_devs_change(wireless_get_current_devs(), wls_dev, false);                                         \
                }                                                                                                              \
                if (wls_process_long_press_token == INVALID_DEFERRED_TOKEN) {                                                  \
                    wls_process_long_press_token = defer_exec(WLS_KEYCODE_PAIR_TIME, wls_process_long_press, &keycode_shadow); \
                }                                                                                                              \
            } else {                                                                                                           \
                cancel_deferred_exec(wls_process_long_press_token);                                                            \
                wls_process_long_press_token = INVALID_DEFERRED_TOKEN;                                                         \
            }                                                                                                                  \
        } while (false)

    switch (keycode) {
        case KC_BT1: {
            uint8_t mode = confinfo.devs;
            hs_modeio_detection(true, &mode, confinfo.last_btdevs);
            if ((mode == hs_bt) || (mode == hs_wireless) || (mode == hs_none)) {
                WLS_KEYCODE_EXEC(DEVS_BT1);
                hs_rgb_blink_set_timer(timer_read32());
            }
            return false;
        }
        case KC_BT2: {
            uint8_t mode = confinfo.devs;
            hs_modeio_detection(true, &mode, confinfo.last_btdevs);
            if ((mode == hs_bt) || (mode == hs_wireless) || (mode == hs_none)) {
                WLS_KEYCODE_EXEC(DEVS_BT2);
                hs_rgb_blink_set_timer(timer_read32());
            }
            return false;
        }
        case KC_BT3: {
            uint8_t mode = confinfo.devs;
            hs_modeio_detection(true, &mode, confinfo.last_btdevs);
            if ((mode == hs_bt) || (mode == hs_wireless) || (mode == hs_none)) {
                WLS_KEYCODE_EXEC(DEVS_BT3);
                hs_rgb_blink_set_timer(timer_read32());
            }
            return false;
        }
        case KC_2G4: {
            uint8_t mode = confinfo.devs;
            hs_modeio_detection(true, &mode, confinfo.last_btdevs);
            if ((mode == hs_2g4) || (mode == hs_wireless) || (mode == hs_none)) {
                WLS_KEYCODE_EXEC(DEVS_2G4);
                hs_rgb_blink_set_timer(timer_read32());
            }
            return false;
        }
        case KC_USB: {
            if (record->event.pressed) {
                wireless_devs_change(wireless_get_current_devs(), DEVS_USB, false);
                hs_rgb_blink_set_timer(timer_read32());
            }
            return false;
        }
        case HS_BATQ: {
            inqbat_flag = record->event.pressed;
            return false;
        }
        default:
            return true;
    }
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_wls(keycode, record)) {
        return false;
    }
    return process_record_user(keycode, record);
}
#endif
