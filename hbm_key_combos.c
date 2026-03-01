#include "hbm_key_combos.h"
#include "hbm_keycodes.h"

// Combo for caps word.

const uint16_t PROGMEM caps_word_combo[] = {HBM_NAV, HBM_NUM, COMBO_END};

// Combos for function and controls layer.

const uint16_t PROGMEM ctls_layer_combo[] = {HBM_RSYM, HBM_NAV, COMBO_END};
const uint16_t PROGMEM func_layer_combo[] = {HBM_NUM, HBM_LSYM, COMBO_END};

// Combos for corner keys.

const uint16_t PROGMEM q_combo[]    = {KC_W,    KC_F,    COMBO_END};
const uint16_t PROGMEM b_combo[]    = {KC_F,    KC_P,    COMBO_END};
const uint16_t PROGMEM j_combo[]    = {KC_L,    KC_U,    COMBO_END};
const uint16_t PROGMEM y_combo[]    = {KC_U,    KC_BSPC, COMBO_END};
const uint16_t PROGMEM z_combo[]    = {KC_X,    KC_C,    COMBO_END};
const uint16_t PROGMEM slsh_combo[] = {KC_COMM, KC_DOT,  COMBO_END};

// Combos for corner keys in the symbol layers.

const uint16_t PROGMEM sym_grv_combo[]  = {HBM_AT,   HBM_HASH, COMBO_END};
const uint16_t PROGMEM sym_perc_combo[] = {HBM_HASH, KC_DLR,   COMBO_END};
const uint16_t PROGMEM sym_circ_combo[] = {KC_AMPR,  KC_ASTR,  COMBO_END};
const uint16_t PROGMEM sym_plus_combo[] = {KC_ASTR,  KC_DEL,   COMBO_END};

// Combos for corner keys in nav layer.

const uint16_t PROGMEM nav_home_combo[] = {KC_LEFT, KC_DOWN,  COMBO_END};
const uint16_t PROGMEM nav_end_combo[]  = {KC_UP,   KC_RIGHT, COMBO_END};

// Combo definitions.

combo_t key_combos[] = {
  COMBO(caps_word_combo,  CW_TOGG),
  COMBO(func_layer_combo, HBM_FUNC),
  COMBO(ctls_layer_combo, HBM_CTLS),
  COMBO(q_combo,          KC_Q),
  COMBO(b_combo,          KC_B),
  COMBO(j_combo,          KC_J),
  COMBO(y_combo,          KC_Y),
  COMBO(z_combo,          KC_Z),
  COMBO(slsh_combo,       KC_SLSH),
  COMBO(sym_grv_combo,    KC_GRV),
  COMBO(sym_perc_combo,   KC_PERC),
  COMBO(sym_circ_combo,   KC_CIRC),
  COMBO(sym_plus_combo,   KC_PLUS),
  COMBO(nav_home_combo,   KC_HOME),
  COMBO(nav_end_combo,    KC_END),
};

