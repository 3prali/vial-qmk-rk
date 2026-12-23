// Copyright 2024 SDK (@sdk66)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

/*
 * NOTE: Tri-mode peripheral pins below match the shared Hangsheng/RK WB32FQ95
 * platform (rk/b98_3m, rk/r87pro_iso_3m). None conflict with R65's matrix,
 * encoder (B6/B7), LED enable (A5), or WS2812 (B15) pins. If your R65 PCB
 * revision uses different pins for mode switch, charging, or UART, adjust here
 * and in wls/wls.h.
 */

#define USB_POWER_EN_PIN                    B1  // USB power enable pin
#define LED_POWER_EN_PIN                    A5  // LED power enable pin
#define HS_BAT_CABLE_PIN                    A7  // USB cable insertion detection pin
#define HS_LED_BOOSTING_PIN                 D2  // LED power boost pin

#define BAT_FULL_PIN                        A15
#define BAT_FULL_STATE                      1

#define HS_RGB_INDICATOR_COUNT              67
#define HS_RGB_BAT_COUNT                    1

/* Device Name Definition */
#define MD_BT1_NAME                         "RK R65 BT1"
#define MD_BT2_NAME                         "RK R65 BT2"
#define MD_BT3_NAME                         "RK R65 BT3"
#define MD_DONGLE_MANUFACTURER              "RK"
#define MD_DONGLE_PRODUCT                   "RK R65 2.4G Dongle"

/* Device Connection RGB Indicator Light Index And Color */
#define HS_RGB_BLINK_INDEX_BT1              51  // Q
#define HS_RGB_BLINK_INDEX_BT2              50  // W
#define HS_RGB_BLINK_INDEX_BT3              49  // E
#define HS_RGB_BLINK_INDEX_2G4              48  // R
#define HS_RGB_BLINK_INDEX_USB              47  // T

#define HS_LBACK_COLOR_BT1                  RGB_BLUE
#define HS_LBACK_COLOR_BT2                  RGB_BLUE
#define HS_LBACK_COLOR_BT3                  RGB_BLUE
#define HS_LBACK_COLOR_2G4                  RGB_GREEN
#define HS_LBACK_COLOR_USB                  RGB_WHITE

#define HS_PAIR_COLOR_BT1                   RGB_BLUE
#define HS_PAIR_COLOR_BT2                   RGB_BLUE
#define HS_PAIR_COLOR_BT3                   RGB_BLUE
#define HS_PAIR_COLOR_2G4                   RGB_GREEN

/* Battery */
#define BATTERY_CAPACITY_LOW                15
#define BATTERY_CAPACITY_STOP               0
#define RGB_MATRIX_BAT_INDEX_MAP            {54, 55, 56, 57, 58, 59, 60, 61, 62, 63} // 1..0

/* Status Indicator Lamp */
#define HS_MATRIX_BLINK_INDEX_BAT           3   // Space
#define HS_RGB_INDEX_CAPS                   24  // Caps Lock
#define HS_RGB_INDEX_WIN_LOCK               1   // Left GUI
#define HS_CAPS_LED_PIN                     B0  // Dedicated Caps Lock LED (active-low)

/* UART (to wireless SoC) */
#define UART_DRIVER                         SD3
#define UART_TX_PIN                         C10
#define UART_RX_PIN                         C11
#define UART_TX_PAL_MODE                    7
#define UART_RX_PAL_MODE                    7

/* Encoder */
#define ENCODER_MAP_KEY_DELAY               10
#define ENCODER_RESOLUTION                  4
#define ENCODER_COMMON_PIN                  B8

/* SPI */
#define SPI_DRIVER                          SPIDQ
#define SPI_SCK_PIN                         B3
#define SPI_MOSI_PIN                        B5
#define SPI_MISO_PIN                        B4

/* External Flash (EEPROM wear leveling) */
#define EXTERNAL_FLASH_SPI_SLAVE_SELECT_PIN C12
#define WEAR_LEVELING_LOGICAL_SIZE          (WEAR_LEVELING_BACKING_SIZE / 2)

/* USB Raw HID Stability */
#define RAW_IN_CAPACITY                     8
#define RAW_OUT_CAPACITY                    8
#define USB_POLLING_INTERVAL_MS             2

/* RGB Matrix */
#define WS2812_BYTE_ORDER                   WS2812_BYTE_ORDER_GRB
#define RGB_MATRIX_LED_FLUSH_LIMIT          16
#define RGB_MATRIX_FRAMEBUFFER_EFFECTS
#define RGB_MATRIX_KEYPRESSES

/* WS2812 */
#define WS2812_SPI_DRIVER                   SPIDM2
#define WS2812_SPI_DIVISOR                  32

/* Default Effects */
#define RGB_MATRIX_DEFAULT_ON               true
#define RGB_MATRIX_DEFAULT_MODE             RGB_MATRIX_CYCLE_LEFT_RIGHT
#define RGB_MATRIX_DEFAULT_HUE              0
#define RGB_MATRIX_DEFAULT_SAT              255
