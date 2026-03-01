#pragma once

#include QMK_KEYBOARD_H

// Define layers.

enum {
  LAYER_BASE,
  LAYER_LBASEM,
  LAYER_RBASEM,
  LAYER_LBASEX,
  LAYER_RBASEX,
  LAYER_LSYM,
  LAYER_RSYM,
  LAYER_LSYMX,
  LAYER_RSYMX,
  LAYER_NAV,
  LAYER_NUM,
  LAYER_NAVX,
  LAYER_NUMX,
  LAYER_FUNC,
  LAYER_FUNCX,
  LAYER_CTLS
};

// Default symbol layout is UK ISO with an optional US layout.

#ifdef HBM_US_SYMBOLS_ENABLE
#  define HBM_TILD KC_TILD
#  define HBM_GRV  KC_GRV
#else
#  define HBM_TILD S(KC_NUBS)
#  define HBM_GRV  KC_NUBS
#endif

// Swap back space and y.

#ifdef HBM_BASE_LAYER_BSPC_ENABLE
#  define HBM_Y    KC_BSPC
#  define HBM_BSPC KC_Y
#else
#  define HBM_Y    KC_Y
#  define HBM_BSPC KC_BSPC
#endif

// Keycodes for Windows.

#define HBM_PREV_DESK C(G(KC_LEFT))
#define HBM_NEXT_DESK C(G(KC_RIGHT))
#define HBM_PREV_TAB  C(S(KC_TAB))
#define HBM_NEXT_TAB  C(KC_TAB)

// Keycodes for 1Password.

#define HBM_ONE_PASS  C(S(KC_SPC))
#define HBM_AUTO_TYPE S(KC_ENT)

// Layer-tap keycodes for the base layer.

#define HBM_R_RSYM   LT(LAYER_RSYM,   KC_R)
#define HBM_S_NAV    LT(LAYER_NAV,    KC_S)
#define HBM_T_RBASEX LT(LAYER_RBASEX, KC_T)

#define HBM_N_LBASEX LT(LAYER_LBASEX, KC_N)
#define HBM_E_NUM    LT(LAYER_NUM,    KC_E)
#define HBM_I_LSYM   LT(LAYER_LSYM,   KC_I)

// Layer-tap keycodes for the base layer thumb keys.

#define HBM_SPC_RBASEM LT(LAYER_RBASEM, KC_SPC)
#define HBM_ENT_LBASEM LT(LAYER_LBASEM, KC_ENT)

// Oneshot layer keycodes used in higher layers.

#define HBM_LSYM  OSL(LAYER_LSYM)
#define HBM_LSYMX OSL(LAYER_LSYMX)
#define HBM_RSYM  OSL(LAYER_RSYM)
#define HBM_RSYMX OSL(LAYER_RSYMX)
#define HBM_NAV   OSL(LAYER_NAV)
#define HBM_NAVX  OSL(LAYER_NAVX)
#define HBM_NUM   OSL(LAYER_NUM)
#define HBM_NUMX  OSL(LAYER_NUMX)
#define HBM_FUNC  OSL(LAYER_FUNC)
#define HBM_FUNCX OSL(LAYER_FUNCX)
#define HBM_CTLS  OSL(LAYER_CTLS)

// Custom keycodes.

enum {
  HBM_SAFE_RANGE = SAFE_RANGE,
# ifdef HBM_CUSTOM_KEYS_ENABLE
  HBM_NEXT_WIN,
  HBM_PREV_WIN,
  HBM_SSH_SUSP,
  HBM_VIM_CMD,
# endif
# ifdef HBM_DYNAMIC_MODS_ENABLE
  HBM_LSFT,
  HBM_LCTL,
  HBM_LALT,
  HBM_LGUI,
  HBM_RSFT,
  HBM_RCTL,
  HBM_RALT,
  HBM_RGUI,
# endif
};

// Make sure that the custom key keycodes are still defined if the custom key
// feature is not enabled.

#ifndef HBM_CUSTOM_KEYS_ENABLE
#  define HBM_PREV_WIN A(S(KC_TAB))
#  define HBM_NEXT_WIN A(KC_TAB)
#  define HBM_SSH_SUSP HBM_TILD
#  define HBM_VIM_CMD  KC_ESC
#endif

// Make sure that the dynamic mod keycodes are still defined if dynamic mods are
// not enabled.

#ifndef HBM_DYNAMIC_MODS_ENABLE
#  define HBM_LSFT KC_LSFT
#  define HBM_LCTL KC_LCTL
#  define HBM_LALT KC_LALT
#  define HBM_LGUI KC_LGUI
#  define HBM_RSFT KC_RSFT
#  define HBM_RCTL KC_RCTL
#  define HBM_RALT KC_RALT
#  define HBM_RGUI KC_RGUI
#endif
