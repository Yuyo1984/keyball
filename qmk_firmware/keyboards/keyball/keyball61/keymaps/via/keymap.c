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

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // 基本（大西配列、ホームポジションに修飾キー）
  [0] = LAYOUT_universal(
    _______           , _______           , _______           , _______           , _______           , _______           ,                                              _______           , _______           , _______           , _______           , _______           , _______ ,
    _______           , KC_Q              , KC_COMM           , KC_U              , KC_DOT            , KC_F              ,                                              KC_P              , KC_D              , KC_M              , KC_G              , KC_B              , _______ ,
    _______           , LCTL_T(KC_E)      , LGUI_T(KC_I)      , LSFT_T(KC_A)      , LALT_T(KC_O)      , KC_MINS           ,                                              KC_K              , LALT_T(KC_T)      , RSFT_T(KC_N)      , RGUI_T(KC_S)      , RCTL_T(KC_H)      , _______ ,
    _______           , KC_Z              , KC_X              , KC_C              , KC_V              , KC_SCLN           , KC_LNG2           ,      KC_LNG1           , KC_J              , LT(3,KC_Y)        , KC_R              , KC_W              , KC_L              , _______ ,
    _______           , KC_LGUI           , KC_BTN1           , KC_BTN2           , LT(3,KC_ESC)      , LT(2,KC_SPC)      , LT(1,KC_TAB)      ,      LT(1,KC_BSPC)     , LT(2,KC_ENT)      , _______           , _______           , _______           , KC_RGUI           , _______
  ),

  // 記号
  [1] = LAYOUT_universal(
    _______           , _______           , _______           , _______           , _______           , _______           ,                                              _______           , _______           , _______           , _______           , _______           , _______ ,
    _______           , S(KC_1)           , S(KC_2)           , S(KC_3)           , S(KC_4)           , S(KC_5)           ,                                              S(KC_6)           , S(KC_7)           , S(KC_8)           , S(KC_9)           , S(KC_0)           , _______ ,
    _______           , S(KC_SLSH)        , S(KC_BSLS)        , S(KC_GRV)         , S(KC_QUOT)        , S(KC_SCLN)        ,                                              KC_SLSH           , KC_MINS           , S(KC_EQL)         , KC_LBRC           , KC_RBRC           , _______ ,
    _______           , S(KC_MINS)        , KC_BSLS           , KC_GRV            , KC_QUOT           , KC_SCLN           , _______           ,      _______           , S(KC_COMM)        , KC_EQL            , S(KC_DOT)         , S(KC_LBRC)        , S(KC_RBRC)        , _______ ,
    _______           , _______           , _______           , _______           , _______           , _______           , _______           ,      KC_LNG2           , KC_LNG1           , _______           , _______           , _______           , _______           , _______
  ),

  // 数字・カーソル・メディア
  [2] = LAYOUT_universal(
    _______           , _______           , _______           , _______           , _______           , _______           ,                                              _______           , _______           , _______           , _______           , _______           , _______ ,
    _______           , S(KC_EQL)         , KC_7              , KC_8              , KC_9              , KC_MINS           ,                                              KC_MCTL           , KC_HOME           , KC_PGUP           , KC_PGDN           , KC_END            , _______ ,
    _______           , S(KC_8)           , KC_4              , KC_5              , KC_6              , KC_SLSH           ,                                              KC_UP             , KC_KB_VOLUME_UP   , KC_CAPS           , KC_KB_VOLUME_DOWN , KC_LEFT           , _______ ,
    _______           , KC_0              , KC_1              , KC_2              , KC_3              , KC_DOT            , _______           ,      _______           , KC_DOWN           , KC_MPRV           , KC_MPLY           , KC_MNXT           , KC_RGHT           , _______ ,
    _______           , _______           , _______           , _______           , _______           , _______           , _______           ,      _______           , _______           , _______           , _______           , _______           , _______           , _______
  ),

  // 設定・ファンクション（このレイヤー中はボールがスクロールになる）
  [3] = LAYOUT_universal(
    _______           , _______           , _______           , _______           , _______           , _______           ,                                              _______           , _______           , _______           , _______           , _______           , _______ ,
    _______           , RGB_TOG           , RGB_MOD           , RGB_HUI           , RGB_SAI           , RGB_VAI           ,                                              KC_F9             , KC_F10            , KC_F11            , KC_F12            , RGB_TOG           , _______ ,
    _______           , QK_BOOT           , RGB_RMOD          , RGB_HUD           , RGB_SAD           , RGB_VAD           ,                                              KC_F1             , KC_F2             , KC_F3             , KC_F4             , QK_BOOT           , _______ ,
    _______           , _______           , CPI_I100          , CPI_I1K           , CPI_D1K           , CPI_D100          , _______           ,      _______           , KC_F5             , KC_F6             , KC_F7             , KC_F8             , _______           , _______ ,
    _______           , SCRL_TO           , SCRL_DVI          , SCRL_DVD          , _______           , _______           , _______           ,      KC_BTN1           , KC_BTN2           , _______           , _______           , _______           , _______           , _______
  ),
};
// clang-format on

layer_state_t layer_state_set_user(layer_state_t state) {
    // Auto enable scroll mode when the highest layer is 3
    keyball_set_scroll_mode(get_highest_layer(state) == 3);
    return state;
}

#ifdef OLED_ENABLE

#    include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif
