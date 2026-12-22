// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

enum layers { BASE, NUM, SYM, FN };
enum custom_keycodes { FENCE = SAFE_RANGE };

#define H_TAB HYPR_T(KC_TAB)
#define C_ESC LCTL_T(KC_ESC)
#define C_A   LCTL_T(KC_A)
#define A_S   LALT_T(KC_S)
#define G_D   LGUI_T(KC_D)
#define S_F   LSFT_T(KC_F)
#define S_J   RSFT_T(KC_J)
#define G_K   RGUI_T(KC_K)
#define A_L   LALT_T(KC_L)
#define C_SC  RCTL_T(KC_SCLN)
#define S_MIN LT(SYM, KC_MINS)
#define N_EQL LT(NUM, KC_EQL)
#define A_DEL LALT_T(KC_DEL)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_split_3x6_3(
        H_TAB,   KC_Q, KC_W, KC_E, KC_R, KC_T,      KC_Y, KC_U, KC_I,    KC_O,   KC_P,    KC_BSPC,
        C_ESC,   C_A,  A_S,  G_D,  S_F,  KC_G,      KC_H, S_J,  G_K,     A_L,    C_SC,    KC_QUOT,
        KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B,      KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,
                         KC_LGUI, S_MIN, KC_SPC,    KC_ENT, N_EQL, A_DEL
    ),
    [NUM] = LAYOUT_split_3x6_3(
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,       KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
        KC_LCTL, KC_LCTL, KC_LALT, KC_LGUI, KC_LSFT, XXXXXXX,    KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX, XXXXXXX,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    KC_HOME, KC_PGDN, KC_PGUP, KC_END,  XXXXXXX, XXXXXXX,
                                   _______, _______, _______,    _______, _______, KC_LALT
    ),
    [SYM] = LAYOUT_split_3x6_3(
        KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,    KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______,
        KC_LCTL, KC_LCTL, KC_LALT, KC_LGUI, KC_LSFT, XXXXXXX,    FENCE,   KC_UNDS, KC_PLUS, KC_LBRC, KC_RBRC, KC_BSLS,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, KC_MINS, KC_EQL,  KC_LCBR, KC_RCBR, KC_PIPE,
                                   _______, _______, _______,    _______, _______, KC_LALT
    ),
    [FN] = LAYOUT_split_3x6_3(
        KC_F11,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,      KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F12,
        KC_LCTL, KC_LCTL, KC_LALT, KC_LGUI, KC_LSFT, KC_CAPS,    KC_BRIU, KC_VOLD, KC_MUTE, KC_VOLU, XXXXXXX, XXXXXXX,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    KC_BRID, KC_MPRV, KC_MPLY, KC_MNXT, XXXXXXX, XXXXXXX,
                                   _______, _______, _______,    _______, _______, KC_LALT
    )
};

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, NUM, SYM, FN);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode != FENCE) return true;
    if (record->event.pressed) {
        for (uint8_t i = 0; i < 3; ++i) tap_code(KC_GRV);
    }
    return false;
}

const uint16_t PROGMEM shifts[] = {KC_LSFT, KC_RSFT, COMBO_END};
combo_t key_combos[] = {COMBO(shifts, CW_TOGG)};

bool combo_should_trigger(uint16_t index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    return get_highest_layer(layer_state) == BASE;
}

static bool home_mod(uint16_t keycode) {
    switch (keycode) {
        case C_A: case A_S: case G_D: case S_F:
        case S_J: case G_K: case A_L: case C_SC: return true;
        default: return false;
    }
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case A_DEL: return 100;
        case C_ESC: case S_MIN: case N_EQL: return 200;
        default: return TAPPING_TERM;
    }
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    if (keycode == S_MIN || keycode == N_EQL || keycode == C_ESC) return 0;
    return keycode == A_DEL ? 100 : QUICK_TAP_TERM;
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return home_mod(keycode) || keycode == H_TAB;
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == C_ESC || keycode == S_MIN || keycode == N_EQL || keycode == A_DEL;
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    // Shift mod-taps use a shorter window than the other mod-taps.
    if ((keycode == S_F || keycode == S_J) && is_flow_tap_key(prev_keycode)) {
        return 100;
    }
    if ((home_mod(keycode) || keycode == H_TAB) && is_flow_tap_key(prev_keycode))
        return FLOW_TAP_TERM;
    return 0;
}

// Corne rev1 uses four matrix rows per half. Thumbs work with either hand.
bool get_chordal_hold(uint16_t keycode, keyrecord_t *record, uint16_t other_keycode, keyrecord_t *other_record) {
    // Space and Enter are the same on every layer, so pressing one settles a layer key as its tap.
    if (keycode == S_MIN || keycode == N_EQL) {
        return other_keycode != KC_SPC && other_keycode != KC_ENT;
    }
    if (!home_mod(keycode)) return true;
    const uint8_t rows = MATRIX_ROWS / 2;
    const uint8_t other = other_record->event.key.row;
    return other % rows == rows - 1 || record->event.key.row / rows != other / rows;
}

#ifdef OLED_ENABLE
bool oled_task_user(void) {
    if (!is_keyboard_master()) {
        oled_write_P(PSTR("CORNE"), false);
        return false;
    }
    switch (get_highest_layer(layer_state)) {
        case FN:  oled_write_ln_P(PSTR("FN  "), false); break;
        case SYM: oled_write_ln_P(PSTR("SYM "), false); break;
        case NUM: oled_write_ln_P(PSTR("NUM "), false); break;
        default:  oled_write_ln_P(PSTR("BASE"), false);
    }
    uint8_t mods = get_mods();
    oled_write_P(PSTR("C"), mods & MOD_MASK_CTRL);
    oled_write_P(PSTR("A"), mods & MOD_MASK_ALT);
    oled_write_P(PSTR("G"), mods & MOD_MASK_GUI);
    oled_write_ln_P(PSTR("S"), mods & MOD_MASK_SHIFT);
    oled_write_P(PSTR("WORD"), is_caps_word_on());
    return false;
}
#endif
