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

// Delay between the modifiers and the mouse click (and between releasing the
// click and the modifiers). Keyboard and mouse reports are separate HID
// reports, and without a gap the host (e.g. Blender) can see the click before
// the modifiers, or the modifiers lifted before the button is released.
// QMK's built-in C(MS_BTN1)-style keycodes send them back to back, which is
// why those don't work reliably for this.
#ifndef MOD_CLICK_DELAY_MS
#    define MOD_CLICK_DELAY_MS 3
#endif

enum layers {
    WIN_BASE,
    BLENDER,
    PLASTICITY,
    WIN_FN,
};

enum custom_keycodes {
    // Modifier + mouse button keys. Keep these together: they index mod_clicks[].
    CTRL_BTN1 = SAFE_RANGE,
    CTRL_BTN2,
    CTRL_BTN3,
    SHFT_BTN1,
    SHFT_BTN2,
    SHFT_BTN3,
    ALT_BTN1,
    ALT_BTN2,
    ALT_BTN3,
    SA_BTN1,
    CS_BTN1,
    CA_BTN1,
    CSA_BTN1,
    MOD_CLICK_LAST = CSA_BTN1,

    RESET_MODS,
};

typedef struct {
    uint8_t mods;
    uint8_t button;
} mod_click_t;

#define LCTL_BIT MOD_BIT(KC_LCTL)
#define LSFT_BIT MOD_BIT(KC_LSFT)
#define LALT_BIT MOD_BIT(KC_LALT)

static const mod_click_t mod_clicks[] = {
    [CTRL_BTN1 - CTRL_BTN1] = {LCTL_BIT, MS_BTN1},
    [CTRL_BTN2 - CTRL_BTN1] = {LCTL_BIT, MS_BTN2},
    [CTRL_BTN3 - CTRL_BTN1] = {LCTL_BIT, MS_BTN3},
    [SHFT_BTN1 - CTRL_BTN1] = {LSFT_BIT, MS_BTN1},
    [SHFT_BTN2 - CTRL_BTN1] = {LSFT_BIT, MS_BTN2},
    [SHFT_BTN3 - CTRL_BTN1] = {LSFT_BIT, MS_BTN3},
    [ALT_BTN1 - CTRL_BTN1]  = {LALT_BIT, MS_BTN1},
    [ALT_BTN2 - CTRL_BTN1]  = {LALT_BIT, MS_BTN2},
    [ALT_BTN3 - CTRL_BTN1]  = {LALT_BIT, MS_BTN3},
    [SA_BTN1 - CTRL_BTN1]   = {LSFT_BIT | LALT_BIT, MS_BTN1},
    [CS_BTN1 - CTRL_BTN1]   = {LCTL_BIT | LSFT_BIT, MS_BTN1},
    [CA_BTN1 - CTRL_BTN1]   = {LCTL_BIT | LALT_BIT, MS_BTN1},
    [CSA_BTN1 - CTRL_BTN1]  = {LCTL_BIT | LSFT_BIT | LALT_BIT, MS_BTN1},
};

_Static_assert(sizeof(mod_clicks) / sizeof(mod_clicks[0]) == MOD_CLICK_LAST - CTRL_BTN1 + 1, "mod_clicks[] must have one entry per modifier+click keycode");

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [WIN_BASE] = LAYOUT(
        KC_ESC,                            CTRL_BTN3,      CS_BTN1,   KC_F3,      KC_F4,     KC_F5,
        KC_GRV,         SHFT_BTN1,         SHFT_BTN3,      SA_BTN1,   KC_X,       KC_Y,      KC_DEL,
        KC_TAB,         MS_BTN1,           MS_BTN3,        MS_BTN2,    KC_R,      KC_T,
        KC_CAPS,        CTRL_BTN1,         ALT_BTN1,       CA_BTN1,   KC_S,       KC_G,
        OSM(MOD_LSFT),  C(KC_Z),           C(KC_X),        C(KC_C),   C(KC_V),
        OSM(MOD_LCTL),                     OSM(MOD_LALT),  KC_LGUI,   OSL(WIN_FN),KC_SPC),

    [BLENDER] = LAYOUT(
        KC_ESC,                            CTRL_BTN3,      CS_BTN1,   KC_F3,      KC_F4,     KC_F5,
        KC_GRV,         SHFT_BTN1,         SHFT_BTN3,      SA_BTN1,   KC_X,       KC_Y,      KC_Z,
        KC_TAB,         MS_BTN1,           MS_BTN3,        MS_BTN2,    CSA_BTN1,  KC_T,
        KC_CAPS,        CTRL_BTN1,         ALT_BTN1,       ALT_BTN3,  CA_BTN1,    KC_G,
        OSM(MOD_LSFT),  C(KC_Z),           C(KC_X),        C(KC_C),   C(KC_V),
        OSM(MOD_LCTL),                     OSM(MOD_LALT),  KC_LGUI,   OSL(WIN_FN),KC_SPC),

    [PLASTICITY] = LAYOUT(
        KC_ESC,                            CTRL_BTN3,      CS_BTN1,   KC_F3,      KC_F4,     KC_F5,
        KC_GRV,         SHFT_BTN1,         SHFT_BTN3,      SA_BTN1,   KC_X,       KC_Y,      KC_DEL,
        KC_TAB,         MS_BTN1,           MS_BTN3,        MS_BTN2,    CSA_BTN1,  KC_T,
        KC_CAPS,        CTRL_BTN1,         ALT_BTN1,       CA_BTN1,   KC_S,       KC_G,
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
    if (keycode >= CTRL_BTN1 && keycode <= MOD_CLICK_LAST) {
        const mod_click_t *mc = &mod_clicks[keycode - CTRL_BTN1];
        if (record->event.pressed) {
            register_mods(mc->mods); // sends the keyboard report
            wait_ms(MOD_CLICK_DELAY_MS);
            register_code(mc->button);
        } else {
            unregister_code(mc->button);
            wait_ms(MOD_CLICK_DELAY_MS);
            unregister_mods(mc->mods);
        }
        return false;
    }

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
