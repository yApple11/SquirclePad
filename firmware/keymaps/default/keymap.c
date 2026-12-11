// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#define HOLD_TIME 300 // ms: hold the encoder button longer than this to jump back to the base layer

enum custom_keycodes {
    NEXT_LYR = SAFE_RANGE, // tap: next layer, hold: back to base layer
};

enum layers {
    _BASE,
    _MATH,
    _ONSHAPE,
    _MUSIC,
    _WRITING,
    LAYER_COUNT // number of layers (always keep this last)
};

// rotary encoder: what turning the knob does on each layer (the knob's button is NEXT_LYR)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]    = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }, // volume
    [_MATH]    = { ENCODER_CCW_CW(KC_LEFT, KC_RGHT) }, // move cursor through an equation
    [_ONSHAPE] = { ENCODER_CCW_CW(MS_WHLU, MS_WHLD) }, // scroll wheel = zoom
    [_MUSIC]   = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }, // volume
    [_WRITING] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }  // volume
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint16_t press_timer; // when the encoder button was pressed

    if (keycode == NEXT_LYR) {
        if (record->event.pressed) {
            press_timer = timer_read();                       // start timing the press
        } else if (timer_elapsed(press_timer) < HOLD_TIME) {  // short tap
            uint8_t now = get_highest_layer(layer_state);     // current layer
            layer_move((now + 1) % LAYER_COUNT);              // next layer, wraps back to 0 after the last
        } else {                                              // long hold
            layer_move(_BASE);
        }
        return false;
    }
    return true;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    uint8_t layerNumber = get_highest_layer(state); // current layer

    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    rgblight_sethsv_noeeprom(HSV_OFF); // clear all LEDs
    rgblight_sethsv_at(HSV_GREEN, 0);  // LED 0 is always green (power indicator)

    // each layer gets its own color, and lights (layer number + 1) LEDs after LED 0
    switch (layerNumber) {
        case _MATH:    rgblight_sethsv_range(HSV_BLUE,   1, layerNumber + 2); break;
        case _ONSHAPE: rgblight_sethsv_range(HSV_ORANGE, 1, layerNumber + 2); break;
        case _MUSIC:   rgblight_sethsv_range(HSV_PURPLE, 1, layerNumber + 2); break;
        default:       rgblight_sethsv_range(HSV_WHITE,  1, layerNumber + 2); break;
    }
    return state;
}

void keyboard_post_init_user(void) {
    rgblight_enable_noeeprom();        // LEDs on, without saving
    layer_state_set_user(layer_state); // draw the starting layer's LEDs
}

void suspend_wakeup_init_user(void) {
    layer_state_set_user(layer_state); // redraw the layer LEDs after the computer wakes up
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     *         (ENC)   <- encoder button
     * ┌───┬───┬───┐
     * │ A │ B │ C │
     * ├───┼───┼───┤
     * │ D │ E │ F │
     * └───┴───┴───┘
     */

    // Modifier wrappers (on Mac, G = cmd, A = option, C = control, S = shift):
    //   G(KC_W) = cmd+w,  S(KC_5) = shift+5 = %,  C(G(KC_Q)) = ctrl+cmd+q
    // Full keycode list: https://docs.qmk.fm/keycodes_basic

    [_BASE] = LAYOUT(
        NEXT_LYR,
        //lock screen   close tab   new tab
        C(G(KC_Q)),     G(KC_W),    G(KC_T),
        //Claude duet   launchpad   Raycast
        G(KC_ENTER),    KC_LPAD,    A(KC_SPACE)
    ),
    [_MATH] = LAYOUT(
        KC_TRNS,
        //+             -             ^
        KC_KP_PLUS,     KC_KP_MINUS,  S(KC_6),
        //*             /             √
        KC_KP_ASTERISK, KC_KP_SLASH,  A(KC_V)
    ),
    [_ONSHAPE] = LAYOUT(
        KC_TRNS,
        //sketch        line        dimension
        S(KC_S),        KC_L,       KC_D,
        //equal         fillet      extrude
        KC_E,           S(KC_F),    S(KC_E)
    ),
    [_MUSIC] = LAYOUT(
        KC_TRNS,
        //previous      play/pause  next
        KC_MPRV,        KC_MPLY,    KC_MNXT,
        //mute          rewind      fast forward
        KC_MUTE,        KC_MRWD,    KC_MFFD
    ),
    [_WRITING] = LAYOUT(
        KC_TRNS,
        //copy          paste       formatted paste
        G(KC_C),        G(KC_V),    G(S(KC_V)),
        //Claude duet   play/pause  next
        G(KC_ENTER),    KC_MPLY,    KC_MNXT
    )
};
