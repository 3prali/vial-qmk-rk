// Copyright 2024 SDK (@sdk66)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "features/socd_cleaner.h"

socd_cleaner_t socd_v = {{KC_W, KC_S}, SOCD_CLEANER_LAST};
socd_cleaner_t socd_h = {{KC_A, KC_D}, SOCD_CLEANER_LAST};

enum layer_names {
    _BASE,     // 0
    _BASE_FN,  // 1
    _MAC,      // 2
    _MAC_FN    // 3
};

enum custom_keycodes {
    SWITCH_FN = HS_BATQ + 1,
    SOCD_TOGGLE
};

bool fn_mode      = false;
bool socd_enabled = true;

const uint16_t number_to_function[] PROGMEM = {
    KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SOCD_TOGGLE:
            if (record->event.pressed) {
                socd_enabled = !socd_enabled;
            }
            return false;
    }

    if (socd_enabled) {
        if (!process_socd_cleaner(keycode, record, &socd_v)) {
            return false;
        }
        if (!process_socd_cleaner(keycode, record, &socd_h)) {
            return false;
        }
    }

    if (keycode == SWITCH_FN) {
        if (record->event.pressed) {
            fn_mode = !fn_mode;
        }
        return false;
    }

    if (fn_mode) {
        if ((keycode >= KC_1 && keycode <= KC_0) || keycode == KC_MINS || keycode == KC_EQL) {
            uint8_t index = keycode - KC_1;

            if (keycode == KC_MINS) {
                index = 10;
            } else if (keycode == KC_EQL) {
                index = 11;
            }

            if (record->event.pressed) {
                register_code(pgm_read_word(&number_to_function[index]));
            } else {
                unregister_code(pgm_read_word(&number_to_function[index]));
            }
            return false;
        }
    }

    return true;
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_BASE] = LAYOUT( /* Base */
        KC_ESC,   KC_1,       KC_2,       KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,       KC_MINS,  KC_EQL,   KC_BSPC,   KC_MUTE,
        KC_TAB,   KC_Q,       KC_W,       KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,       KC_LBRC,  KC_RBRC,  KC_ENT,    KC_DEL,
        KC_CAPS,  KC_A,       KC_S,       KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,    KC_QUOT,  KC_BSLS,             KC_PGUP,
        KC_LSFT,  KC_NUBS,    KC_Z,       KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,     KC_SLSH,  KC_RSFT,  KC_UP,     KC_PGDN,
        KC_LCTL,  KC_LGUI,    KC_LALT,                        KC_SPC,                       KC_RALT,  MO(1),                KC_LEFT,            KC_DOWN,   KC_RGHT
    ),

    [_BASE_FN] = LAYOUT( /* Base FN */
        KC_GRV,   KC_F1,      KC_F2,      KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,     KC_F11,   KC_F12,   QK_BOOT,   _______,
        _______,  KC_BT1,     KC_BT2,     KC_BT3,   KC_2G4,   KC_USB,   _______,  _______,  _______,  _______,  _______,    KC_HOME,  KC_SCRL,  RM_NEXT,   KC_INS,
        _______,  TO(0),      TO(2),      _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    KC_PSCR,  _______,             KC_PAUSE,
        _______,  _______,    _______,    _______,  SOCD_TOGGLE, _______, HS_BATQ, NK_TOGG, _______,  RM_HUEU,  _______,    _______,  _______,  RM_VALU,   KC_END,
        SWITCH_FN, GU_TOGG,   _______,                        EE_CLR,                       _______,  _______,              RM_SPDD,            RM_VALD,   RM_SPDU
    ),

    [_MAC] = LAYOUT( /* Mac */
        KC_ESC,   KC_1,       KC_2,       KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,       KC_MINS,  KC_EQL,   KC_BSPC,   KC_MUTE,
        KC_TAB,   KC_Q,       KC_W,       KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,       KC_LBRC,  KC_RBRC,  KC_ENT,    KC_DEL,
        KC_CAPS,  KC_A,       KC_S,       KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,    KC_QUOT,  KC_BSLS,             KC_PGUP,
        KC_LSFT,  KC_NUBS,    KC_Z,       KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,     KC_SLSH,  KC_RSFT,  KC_UP,     KC_PGDN,
        KC_LCTL,  KC_LALT,    KC_LGUI,                        KC_SPC,                       KC_RGUI,  MO(3),                KC_LEFT,            KC_DOWN,   KC_RGHT
    ),

    [_MAC_FN] = LAYOUT( /* Mac FN */
        KC_GRV,   KC_F1,      KC_F2,      KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,     KC_F11,   KC_F12,   QK_BOOT,   _______,
        _______,  KC_BT1,     KC_BT2,     KC_BT3,   KC_2G4,   KC_USB,   _______,  _______,  _______,  _______,  _______,    KC_HOME,  KC_SCRL,  RM_NEXT,   KC_INS,
        _______,  TO(0),      TO(2),      _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    KC_PSCR,  _______,             KC_PAUSE,
        _______,  _______,    _______,    _______,  SOCD_TOGGLE, _______, HS_BATQ, NK_TOGG, _______,  RM_HUEU,  _______,    _______,  _______,  RM_VALU,   KC_END,
        SWITCH_FN, _______,   _______,                        EE_CLR,                       _______,  _______,              RM_SPDD,            RM_VALD,   RM_SPDU
    ),
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]    = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [_BASE_FN] = {ENCODER_CCW_CW(_______, _______)},
    [_MAC]     = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [_MAC_FN]  = {ENCODER_CCW_CW(_______, _______)},
};
#endif

// clang-format on
