/* Copyright 2023 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

enum layers {
    WIN_BASE,
    BLENDER,
    PLASTICITY,
    WIN_FN,
};

enum custom_keycodes {
    RESET_MODS = SAFE_RANGE,
};

// Modifier+click keys use QMK's built-in modifier-wrapped keycodes:
//   C() Ctrl, S() Shift, A() Alt, LCS() Ctrl+Shift, LSA() Shift+Alt,
//   LCA() Ctrl+Alt, MEH() Ctrl+Shift+Alt.
// One-shot modifiers lock on double-tap (ONESHOT_TAP_TOGGLE in config.h).

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [WIN_BASE] = LAYOUT(
        KC_ESC,                            C(MS_BTN3),     LCS(MS_BTN1), KC_F3,      KC_F4,     KC_F5,
        KC_GRV,         S(MS_BTN1),        S(MS_BTN3),     LSA(MS_BTN1), KC_X,       KC_Y,      KC_DEL,
        KC_TAB,         MS_BTN1,           MS_BTN3,        MS_BTN2,    KC_R,      KC_T,
        KC_CAPS,        C(MS_BTN1),        A(MS_BTN1),     LCA(MS_BTN1),KC_S,       KC_G,
        OSM(MOD_LSFT),  C(KC_Z),           C(KC_X),        C(KC_C),   C(KC_V),
        OSM(MOD_LCTL),                     OSM(MOD_LALT),  KC_LGUI,   OSL(WIN_FN),KC_SPC),

    [BLENDER] = LAYOUT(
        KC_ESC,                            C(MS_BTN3),     LCS(MS_BTN1), KC_F3,      KC_F4,     KC_F5,
        KC_GRV,         S(MS_BTN1),        S(MS_BTN3),     LSA(MS_BTN1), KC_X,       KC_Y,      KC_Z,
        KC_TAB,         MS_BTN1,           MS_BTN3,        MS_BTN2,    MEH(MS_BTN1), KC_T,
        KC_CAPS,        C(MS_BTN1),        A(MS_BTN1),     A(MS_BTN3),LCA(MS_BTN1), KC_G,
        OSM(MOD_LSFT),  C(KC_Z),           C(KC_X),        C(KC_C),   C(KC_V),
        OSM(MOD_LCTL),                     OSM(MOD_LALT),  KC_LGUI,   OSL(WIN_FN),KC_SPC),

    [PLASTICITY] = LAYOUT(
        KC_ESC,                            C(MS_BTN3),     LCS(MS_BTN1), KC_F3,      KC_F4,     KC_F5,
        KC_GRV,         S(MS_BTN1),        S(MS_BTN3),     LSA(MS_BTN1), KC_X,       KC_Y,      KC_DEL,
        KC_TAB,         MS_BTN1,           MS_BTN3,        MS_BTN2,    MEH(MS_BTN1), KC_T,
        KC_CAPS,        C(MS_BTN1),        A(MS_BTN1),     LCA(MS_BTN1),KC_S,       KC_G,
        OSM(MOD_LSFT),  C(KC_Z),           C(KC_X),        C(KC_C),   C(KC_V),
        OSM(MOD_LCTL),                     OSM(MOD_LALT),  KC_LGUI,   OSL(WIN_FN),KC_SPC),

    [WIN_FN] = LAYOUT(
        _______,                           KC_BRID,        KC_BRIU,       LGUI(KC_TAB),LGUI(KC_E),  _______,
        _______,        TO(WIN_BASE),      TO(BLENDER),    TO(PLASTICITY),_______,     _______,     _______,
        LM_TOGG,        LM_PREV,           LM_BRIU,        LM_NEXT,       _______,     _______,
        _______,        LM_SPDD,           LM_BRID,        LM_SPDU,       _______,     _______,
        _______,        _______,           _______,        _______,       NK_TOGG,
        RESET_MODS,     _______,           _______,        _______,       _______),
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case RESET_MODS:
            if (record->event.pressed) {
                clear_mods();
                clear_weak_mods();
                clear_oneshot_mods();
                clear_oneshot_locked_mods();
                send_keyboard_report();
            }
            return false;

        default:
            return true;
    }
}
