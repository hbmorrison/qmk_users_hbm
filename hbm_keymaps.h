#pragma once

#include "hbm_keycodes.h"

#include QMK_KEYBOARD_H

// Keycodes for keyboards with more than three columns. The keycodes correspond
// to left/right, outer/inner, top/middle/bottom and the values correspond to
// the Colemak DH layout over thirty keys, with a back space in place of the
// semicolon at the top right. A complete top row in the base layer can be
// defined as: KM_LO_T, KM_BASE_LT, KM_LI_T, KM_RI_T, KM_BASE_RT, KM_RO_T.

#ifdef HBM_EXTRA_KEYS_ENABLE
#  define LO_T  KC_Q
#  define LO_M  KC_A
#  define LO_B  KC_Z
#  define LI_T  KC_B
#  define LI_M  KC_G
#  define LI_B  KC_V
#  define RI_T  KC_J
#  define RI_M  KC_M
#  define RI_B  KC_K
#  define RO_T  HBM_BSPC
#  define RO_M  KC_O
#  define RO_B  KC_SLSH
#  define LO_TH KC_TAB
#  define RO_TH KC_ESC
#else
#  define LO_T  KC_NO
#  define LO_M  KC_NO
#  define LO_B  KC_NO
#  define LI_T  KC_NO
#  define LI_M  KC_NO
#  define LI_B  KC_NO
#  define RI_T  KC_NO
#  define RI_M  KC_NO
#  define RI_B  KC_NO
#  define RO_T  KC_NO
#  define RO_M  KC_NO
#  define RO_B  KC_NO
#  define LO_TH KC_NO
#  define RO_TH KC_NO
#endif

// Base layers.

#define BASE_LT KC_W,       KC_F,      KC_P
#define BASE_LM HBM_R_RSYM, HBM_S_NAV, HBM_T_RBASEX
#define BASE_LB KC_X,       KC_C,      KC_D

#define BASE_LTH HBM_SPC_RBASEM

#define BASE_RT KC_L,         KC_U,      HBM_Y
#define BASE_RM HBM_N_LBASEX, HBM_E_NUM, HBM_I_LSYM
#define BASE_RB KC_H,         KC_COMM,   KC_DOT

#define BASE_RTH HBM_ENT_LBASEM

// Base modifier layers.

#define BASEM_LT KC_NO,      HBM_LGUI,   KC_NO
#define BASEM_LM HBM_LALT,   HBM_LCTL,   HBM_LSFT
#define BASEM_LB RCTL(KC_X), RCTL(KC_C), RCTL(KC_V)

#define BASEM_LTH CW_TOGG

#define BASEM_RT KC_NO,    HBM_RGUI, KC_NO
#define BASEM_RM HBM_RSFT, HBM_RCTL, HBM_RALT
#define BASEM_RB KC_NO,    KC_NO,    KC_NO

#define BASEM_RTH CW_TOGG

// Base extension layers.

#define BASEX_LT KC_Q, S(KC_TAB),    KC_B
#define BASEX_LM KC_A, KC_TAB,       KC_G
#define BASEX_LB KC_Z, HBM_ONE_PASS, KC_V

#define BASEX_RO KC_TRNS, HBM_NUM, HBM_LSYMX

#define BASEX_RT KC_J, HBM_VIM_CMD,   HBM_BSPC
#define BASEX_RM KC_M, KC_ESC,        KC_O
#define BASEX_RB KC_K, HBM_AUTO_TYPE, KC_SLSH

#define BASEX_LO HBM_RSYMX, HBM_NAV, KC_TRNS

// Symbol layers.

#define SYM_LT KC_EXLM,  KC_AT,   KC_DLR
#define SYM_LM HBM_TILD, KC_LPRN, KC_LCBR
#define SYM_LB HBM_GRV,  KC_RPRN, KC_RCBR

#define SYM_RO HBM_LSYMX, HBM_FUNC, KC_TRNS

#define SYM_RT KC_AMPR, KC_ASTR, KC_DEL
#define SYM_RM KC_COLN, KC_DQUO, KC_PIPE
#define SYM_RB KC_SCLN, KC_QUOT, KC_BSLS

#define SYM_LO KC_TRNS, HBM_CTLS, HBM_RSYMX

#define SYMX_LT KC_GRV, KC_HASH, KC_PERC
#define SYMX_LM KC_NO,  KC_NO,   KC_LBRC
#define SYMX_LB KC_NO,  KC_NO,   KC_RBRC

#define SYMX_RO KC_TRNS, KC_NO, KC_TRNS

#define SYMX_RT KC_CIRC, KC_UNDS, KC_PLUS
#define SYMX_RM KC_NO,   KC_MINS, KC_EQL
#define SYMX_RB KC_NO,   KC_NO,   KC_NO

#define SYMX_LO KC_TRNS, KC_NO, KC_TRNS

// Navigation layers.

#define NAV_RT HBM_PREV_TAB, KC_UP,        HBM_NEXT_TAB
#define NAV_RM KC_LEFT,      KC_DOWN,      KC_RIGHT
#define NAV_RB HBM_PREV_WIN, HBM_SSH_SUSP, HBM_NEXT_WIN

#define NAV_LO HBM_CTLS, KC_TRNS, HBM_NAVX

#define NAVX_RT HBM_PREV_DESK, KC_PGUP, HBM_NEXT_DESK
#define NAVX_RM KC_HOME,       KC_PGDN, KC_END
#define NAVX_RB KC_NO,         KC_NO,   KC_NO

#define NAVX_LO KC_NO, KC_TRNS, KC_TRNS

// Number layers.

#define NUM_LT KC_1, KC_2, KC_3
#define NUM_LM KC_4, KC_5, KC_6
#define NUM_LB KC_7, KC_8, KC_9

#define NUM_RO HBM_NUMX, KC_TRNS, HBM_FUNC

#define NUMX_LT KC_NO,   KC_NO,   KC_NO
#define NUMX_LM KC_SLSH, KC_DOT,  KC_0
#define NUMX_LB KC_NO,   KC_NO,   KC_NO

#define NUMX_RO KC_TRNS, KC_TRNS, HBM_FUNCX

// Function key layers.

#define FUNC_LT KC_F1, KC_F2, KC_F3
#define FUNC_LM KC_F4, KC_F5, KC_F6
#define FUNC_LB KC_F7, KC_F8, KC_F9

#define FUNC_RO HBM_FUNCX, KC_TRNS, KC_TRNS

#define FUNCX_LT KC_NO,  KC_NO,  KC_NO
#define FUNCX_LM KC_F10, KC_F11, KC_F12
#define FUNCX_LB KC_NO,  KC_NO,  KC_NO

#define FUNCX_RO KC_TRNS, KC_TRNS, KC_TRNS

// Controls layer.

#define CTLS_RT KC_MUTE, KC_MPLY, KC_PSCR
#define CTLS_RM KC_VOLU, KC_MNXT, KC_BRIU
#define CTLS_RB KC_VOLD, KC_MPRV, KC_BRID

#define CTLS_LO KC_TRNS, KC_TRNS, KC_NO
