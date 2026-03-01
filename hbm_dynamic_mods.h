#pragma once

#include QMK_KEYBOARD_H

typedef enum {
  DM_PRESSED,
  DM_INTERRUPTED,
  DM_ONESHOT,
  DM_INACTIVE
} dynamic_mod_state;

typedef struct {
  dynamic_mod_state state;
  uint16_t          keycode;
  uint8_t           modbit;
} dynamic_mod;

#define DYNAMIC_MOD(kc, mb) { \
  .state   = DM_INACTIVE,     \
  .keycode = (kc),            \
  .modbit  = (mb)             \
}

void process_dynamic_mod(uint16_t keycode, keyrecord_t *record, dynamic_mod *dm);

// Should be defined by user.

bool is_dynamic_mod_key(uint16_t keycode);
bool is_dynamic_mod_cancel_key(uint16_t keycode);
bool is_dynamic_mod_ignored_key(uint16_t keycode);
