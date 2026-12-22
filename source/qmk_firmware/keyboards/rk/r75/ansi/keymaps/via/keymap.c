// Copyright 2024 SDK (@sdk66)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "quantum.h"

#include "features/defines.h"
#include "features/indicator_queue.h"
#include "features/tap_hold.h"
#include "features/indicators.h"
#include "features/rgb_keys.h"
#include "features/socd_cleaner.h"

void housekeeping_task_user(void) {
    // Note: We can decide what to do with the MAC Led in this function
    if (IS_LAYER_ON(2) || IS_LAYER_ON(3)) { // if the Ctl layer is active
        gpio_write_pin_low(LED_MAC_PIN);    // low means turn on
    } else {
        gpio_write_pin_high(LED_MAC_PIN); // high means turn off
    }

    if (IS_LAYER_ON(1) || IS_LAYER_ON(4)) { // Check if the layer 2 is active
        // Turn on the Win Lock LED when layer 2 is active
        gpio_write_pin_low(LED_WIN_LOCK_PIN);
    } else {
        // Turn off the Win Lock LED when not on layer 2
        gpio_write_pin_high(LED_WIN_LOCK_PIN);
    } // else we have enabled no_gui, skip re-using the LED
}


// *************
// * SOCD *
// *************
socd_cleaner_t socd_v = {{KC_W, KC_S}, SOCD_CLEANER_LAST};
socd_cleaner_t socd_h = {{KC_A, KC_D}, SOCD_CLEANER_LAST};

// *************
// * Tap Dance *
// *************
enum tap_dance_keys {
    TD_RESET, // require 3 taps to reset board
    TD_CLEAR, // require 3 taps to clear eeprom
    TD_CTL_TG, // require double tap to enable ctl layer
    TD_TG3_MO1
};

// *****************************
// * Custom processing of keys *
// *****************************
enum custom_keycodes {
    SOCDON = SAFE_RANGE,
    SOCDOFF,
    SOCDTOG,
};

static bool td_tg3_mo1_held = false;

void td_tg3_mo1_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count != 1) {
        return;
    }

    if (state->pressed) {
        // Hold: momentarily activate layer 1.
        layer_on(1);
        td_tg3_mo1_held = true;
    } else {
        // Tap: toggle layer 3.
        layer_invert(3);
    }
}

void td_tg3_mo1_reset(tap_dance_state_t *state, void *user_data) {
    if (td_tg3_mo1_held) {
        layer_off(1);
        td_tg3_mo1_held = false;
    }
}
// clang-format off
tap_dance_action_t tap_dance_actions[] = {
    [TD_RESET]   = ACTION_TAP_DANCE_FN(safe_reset),
    [TD_CLEAR]   = ACTION_TAP_DANCE_FN(safe_clear),
    [TD_CTL_TG]  = ACTION_TAP_DANCE_LAYER_TOGGLE(KC_RCTL, 2),
    [TD_TG3_MO1] = ACTION_TAP_DANCE_FN_ADVANCED(
        NULL,
        td_tg3_mo1_finished,
        td_tg3_mo1_reset
    )
};
// clang-format on

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [0] = LAYOUT( /* Base Layer */
        KC_CAPS,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_DEL,   KC_MUTE,
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_HOME,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_PGUP,
        MT(MOD_LCTL, KC_ESC), KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT, KC_ENT, KC_PGDN,
        KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT, KC_UP,
        KC_LCTL,  TD(TD_TG3_MO1), KC_LGUI,                      KC_SPC,                                 KC_LALT, TD(TD_TG3_MO1), KC_LEFT, KC_DOWN, KC_RGHT
    ),

    [1] = LAYOUT( /* Fn Layer */
        KC_TRNS,  KC_MYCM,  KC_WWW_HOME, KC_MAIL, KC_CALC, KC_MSEL, KC_MSTP, KC_MPRV, KC_MPLY, KC_MNXT, KC_MUTE, KC_VOLD, KC_VOLU, KC_SCRL, KC_TRNS,
        SOCDTOG,  KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS,  KC_TRNS, MS_UP,        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, RGB_M_P, RM_PREV, RM_NEXT, RM_TOGG, KC_INS,
        KC_TRNS,  MS_LEFT, MS_DOWN,      MS_RGHT, KC_TRNS, TG(_CTL_LYR), KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_TRNS, KC_TRNS, KC_TRNS, KC_END,
        MS_BTN2,  KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, RM_VALU ,
        KC_TRNS,  KC_TRNS, KC_TRNS,                      MS_BTN1,                                KC_TRNS, MO(4), RM_HUED, RM_VALD, RM_HUEU
    ),

    [2] = LAYOUT( /* Game Layer */
        KC_ESC, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_LALT, KC_TRNS, KC_TRNS, KC_RGUI, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),

    [3] = LAYOUT( /* Numpad Layer */
        KC_TRNS,  KC_BRID,  KC_BRIU,  KC_TRNS,  KC_TRNS,  RM_VALD,  RM_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_SCRL,  KC_TRNS,
        KC_TRNS,  KC_TRNS, KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_BSPC,  KC_PSCR,
        KC_TRNS,  KC_TRNS, KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_P7,    KC_P8,    KC_P9,    KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_INS,
        KC_TRNS,  KC_TRNS, KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_P4,    KC_P5,    KC_P6,    KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_END,
        KC_TRNS,  KC_TRNS, KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_P0,    KC_P1,    KC_P2,    KC_P3,    KC_PCMM,  KC_TRNS,  KC_TRNS,
        KC_TRNS,  KC_TRNS, KC_TRNS,                      KC_TRNS,                                KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS
    ),

    [4] = LAYOUT( /* Reset / EEPROM Layer */
        TD(TD_RESET),    KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
        KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
        KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
        KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
        KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  TD(TD_CLEAR), KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS,  KC_TRNS,  KC_TRNS,                      KC_TRNS,                                KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS
    )
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},  // Volume control on layer 0
    [1] = {ENCODER_CCW_CW(KC_BRID, KC_BRIU)},  // No action on layer 1
    [2] = {ENCODER_CCW_CW(_______, _______)}, // Media rewind/forward on layer 2
    [3] = {ENCODER_CCW_CW(KC_MPRV, KC_MNXT)},  // No action on layer 3
    [4] = {ENCODER_CCW_CW(_______, _______)},  // No action on layer 4
};
#endif
// clang-format on

// SOCD follows the game layer. Fn+` still toggles it by hand.
layer_state_t layer_state_set_user(layer_state_t state) {
    static bool was_game = false;
    bool        game     = IS_LAYER_ON_STATE(state, _CTL_LYR);

    if (game != was_game) {
        was_game             = game;
        socd_cleaner_enabled = game;
        socd_v.held[0] = socd_v.held[1] = false;
        socd_h.held[0] = socd_h.held[1] = false;
    }
    return state;
}

// Caps tap/hold: choose Ctrl as soon as another key is pressed.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == MT(MOD_LCTL, KC_ESC);
}

// Shift + Backspace = Delete
const key_override_t delete_override = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);
const key_override_t *key_overrides[] = {&delete_override};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!process_socd_cleaner(keycode, record, &socd_v)) {
        return false;
    }
    if (!process_socd_cleaner(keycode, record, &socd_h)) {
        return false;
    }
    if (!process_rgb_keys(keycode, record)) {
        return false;
    }

    switch (keycode) {
        case MT(MOD_LCTL, KC_ESC):
            if (record->tap.count == 0) {
                return true; // hold: normal Ctrl
            }
            if (record->event.pressed) {
                register_code(KC_ESC);
            } else {
                wait_ms(30); // keep Esc down long enough for games
                unregister_code(KC_ESC);
            }
            return false;
        case QK_MAGIC_TOGGLE_NKRO:
            if (record->event.pressed) {
                clear_keyboard(); // clear first buffer to prevent stuck keys
                wait_ms(50);
                keymap_config.nkro = !keymap_config.nkro;
                blink_NKRO(keymap_config.nkro);
                wait_ms(50);
                clear_keyboard(); // clear first buffer to prevent stuck keys
                wait_ms(50);
            }
            return false;
        case SOCDON: // Turn SOCD Cleaner on.
            if (record->event.pressed) {
                socd_cleaner_enabled = true;
            }
            return false;
        case SOCDOFF: // Turn SOCD Cleaner off.
            if (record->event.pressed) {
                socd_cleaner_enabled = false;
            }
            return false;
        case SOCDTOG: // Toggle SOCD Cleaner.
            if (record->event.pressed) {
                socd_cleaner_enabled = !socd_cleaner_enabled;
            }
            return false;
        default:
            return true;
    }

    return true;
}
