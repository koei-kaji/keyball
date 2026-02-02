/*
Copyright 2022 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

#include "quantum.h"

enum layers {
    L_BSE,  // base (0)
    L_NAV,  // navigation (1)
    L_MSE,  // mouse (2)
    L_MDA,  // media (3)
    L_NUM,  // number (4)
    L_SYM,  // symbol (5)
};

enum my_tapdance {
    V_ESC,
    COMM_MSE,   // COMMダブルタップで L_MSE へ
    TO_BASE, // ダブルタップで L_BSE へ
};

// カスタムタップダンス関数
void dance_comm_mouse_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        register_code(KC_COMM);
    } else if (state->count == 2) {
        layer_invert(L_MSE);
    }
}

void dance_comm_mouse_reset(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        unregister_code(KC_COMM);
    }
}

void dance_to_base_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 2) {
        layer_invert(L_MSE);
    }
}

void dance_to_base_reset(tap_dance_state_t *state, void *user_data) {
    // 何もしない
}

tap_dance_action_t tap_dance_actions[] = {
    [V_ESC] = ACTION_TAP_DANCE_DOUBLE(KC_V, KC_ESC),
    [COMM_MSE] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_comm_mouse_finished, dance_comm_mouse_reset),
    [TO_BASE] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_to_base_finished, dance_to_base_reset),
};

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case TD(V_ESC):
        case TD(COMM_MSE):
        case TD(TO_BASE):
            return 200;
        default:
            return TAPPING_TERM;
    }
}

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    if (!layer_state_is(L_MSE)) {
        mouse_report.x = 0;
        mouse_report.y = 0;
    }
    return mouse_report;
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [L_BSE] = LAYOUT_right_ball(
  //,---------------------------------------------------------------------------------|                                         |---------------------------------------------------------------------------------------|
     KC_Q         , KC_W          , KC_E          , KC_R          , KC_T              ,                                           KC_Y              , KC_U          , KC_I          , KC_O            , KC_P            ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     LCMD_T(KC_A) , LOPT_T(KC_S)  , LCTL_T(KC_D)  , LSFT_T(KC_F)  , KC_G              ,                                           KC_H              , RSFT_T(KC_J)  , RCTL_T(KC_K)  , ROPT_T(KC_L)    , RCMD_T(KC_TAB)  ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     KC_Z         , ROPT_T(KC_X)  , KC_C          , TD(V_ESC)     , KC_B              ,                                           KC_N              , KC_M          , TD(COMM_MSE)  , LOPT_T(KC_DOT)  , KC_SLSH         ,
  //|-------------+---------------+---------------+---------------+-------------------+-------------------|   |-----------------+-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , XXXXXXX       , XXXXXXX       , MO(L_MDA)     , LT(L_NAV,KC_SPC)  , LT(L_MSE,KC_TAB)  ,    LT(L_SYM,KC_ENT) , LT(L_NUM,KC_BSPC) ,                                                   KC_DEL
  //|-----------------------------------------------------------------------------------------------------|   |---------------------------------------------------------------------------------------------------------|
  ),

  [L_NAV] = LAYOUT_right_ball(
  //,---------------------------------------------------------------------------------|                                         |---------------------------------------------------------------------------------------|
     QK_BOOT      , XXXXXXX       , XXXXXXX       , XXXXXXX       , XXXXXXX           ,                                           XXXXXXX           , RCMD(KC_V)    , RCMD(KC_C)    , RCMD(KC_X)      , RCMD(KC_Z)      ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     KC_LCMD      , KC_LOPT       , KC_LCTL       , KC_LSFT       , XXXXXXX           ,                                           KC_LEFT           , KC_DOWN       , KC_UP         , KC_RGHT         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , KC_ROPT       , XXXXXXX       , XXXXXXX       , XXXXXXX           ,                                           XXXXXXX           , KC_WH_D       , KC_WH_U       , XXXXXXX         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------+-------------------|   |-----------------+-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , XXXXXXX       , XXXXXXX       , XXXXXXX       , _______           , XXXXXXX           ,    KC_ENT           , KC_BSPC           ,                                                   KC_DEL
  //|-----------------------------------------------------------------------------------------------------|   |---------------------------------------------------------------------------------------------------------|
  ),

  [L_MSE] = LAYOUT_right_ball(
  //,---------------------------------------------------------------------------------|                                         |---------------------------------------------------------------------------------------|
     QK_BOOT      , XXXXXXX       , XXXXXXX       , XXXXXXX       , XXXXXXX           ,                                           XXXXXXX           , XXXXXXX       , XXXXXXX       , XXXXXXX         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     KC_LCMD      , KC_LOPT       , KC_LCTL       , KC_LSFT       , XXXXXXX           ,                                           KC_BTN3           , KC_WH_D       , KC_WH_U       , KC_BTN2         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , KC_ROPT       , XXXXXXX       , XXXXXXX       , XXXXXXX           ,                                           XXXXXXX           , KC_BTN1       , TD(TO_BASE)   , XXXXXXX         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------+-------------------|   |-----------------+-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , XXXXXXX       , XXXXXXX       , XXXXXXX       , XXXXXXX           , _______           ,    KC_BTN4          , KC_BTN5           ,                                                   XXXXXXX
  //|-----------------------------------------------------------------------------------------------------|   |---------------------------------------------------------------------------------------------------------|
  ),

  [L_MDA] = LAYOUT_right_ball(
  //,---------------------------------------------------------------------------------|                                         |---------------------------------------------------------------------------------------|
     QK_BOOT      , XXXXXXX       , XXXXXXX       , XXXXXXX       , XXXXXXX           ,                                           XXXXXXX           , XXXXXXX       , XXXXXXX       , XXXXXXX         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     KC_LCMD      , KC_LOPT       , KC_LCTL       , KC_LSFT       , XXXXXXX           ,                                           KC_MPRV           , KC_VOLD       , KC_VOLU       , KC_MNXT         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , KC_ROPT       , XXXXXXX       , XXXXXXX       , XXXXXXX           ,                                           XXXXXXX           , XXXXXXX       , XXXXXXX       , XXXXXXX         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------+-------------------|   |-----------------+-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , XXXXXXX       , XXXXXXX       , _______       , XXXXXXX           , XXXXXXX           ,    KC_MSTP          , KC_MPLY           ,                                                   KC_MUTE
  //|-----------------------------------------------------------------------------------------------------|   |---------------------------------------------------------------------------------------------------------|
  ),

  [L_NUM] = LAYOUT_right_ball(
  //,---------------------------------------------------------------------------------|                                         |---------------------------------------------------------------------------------------|
     KC_LBRC      , KC_P7         , KC_P8         , KC_P9         , KC_RBRC           ,                                           XXXXXXX           , XXXXXXX       , XXXXXXX       , XXXXXXX         , QK_BOOT         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     KC_SCLN      , KC_P4         , KC_P5         , KC_P6         , KC_EQL            ,                                           XXXXXXX           , KC_RSFT       , KC_RCTL       , KC_ROPT         , KC_RCMD         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     KC_GRV       , KC_P1         , KC_P2         , KC_P3         , KC_BSLS           ,                                           XXXXXXX           , XXXXXXX       , KC_LOPT       , XXXXXXX         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------+-------------------|   |-----------------+-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , XXXXXXX       , XXXXXXX       , KC_MINS       , KC_P0             , KC_QUOT           ,    XXXXXXX          , _______           ,                                                   XXXXXXX
  //|-----------------------------------------------------------------------------------------------------|   |---------------------------------------------------------------------------------------------------------|
  ),

  [L_SYM] = LAYOUT_right_ball(
  //,---------------------------------------------------------------------------------|                                         |---------------------------------------------------------------------------------------|
     KC_LCBR      , KC_AMPR       , KC_ASTR       , KC_LPRN       , KC_RCBR           ,                                           XXXXXXX           , XXXXXXX       , XXXXXXX       , XXXXXXX         , QK_BOOT         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     KC_COLN      , KC_DLR        , KC_PERC       , KC_CIRC       , KC_PLUS           ,                                           XXXXXXX           , KC_RSFT       , KC_RCTL       , KC_ROPT         , KC_RCMD         ,
  //|-------------+---------------+---------------+---------------+-------------------|                                         |-------------------+---------------+---------------+-----------------+-----------------|
     KC_TILD      , KC_EXLM       , KC_AT         , KC_HASH       , KC_PIPE           ,                                           XXXXXXX           , XXXXXXX       , KC_LOPT       , XXXXXXX         , XXXXXXX         ,
  //|-------------+---------------+---------------+---------------+-------------------+-------------------|   |-----------------+-------------------+---------------+---------------+-----------------+-----------------|
     XXXXXXX      , XXXXXXX       , XXXXXXX       , KC_UNDS       , KC_RPRN           , KC_DQUO           ,    _______          , XXXXXXX           ,                                                   XXXXXXX
  //|-----------------------------------------------------------------------------------------------------|   |---------------------------------------------------------------------------------------------------------|
  ),
};
// clang-format on

#ifdef OLED_ENABLE

#    include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif
