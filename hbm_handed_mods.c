#include "hbm_handed_mods.h"
#include "hbm_keycodes.h"

// Declare internal functions.

void hbm_process_handed_mod_press(uint16_t, keyrecord_t *);
void hbm_process_handed_mod_release(void);
char hbm_key_handedness(uint16_t);

// State of the left and right modifiers when handedness is being enforced.

static uint16_t lh_mod_state = false;
static uint16_t rh_mod_state = false;

// Enforce handed modifiers.

void hbm_process_handed_mods(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed)
    hbm_process_handed_mod_press(keycode, record);
  else
    hbm_process_handed_mod_release();
}

// Process whether modifiers should be temporarily removed for the given
// keycode, based on whether the keycode is on the left or right side of the
// keyboard.

void hbm_process_handed_mod_press(uint16_t keycode, keyrecord_t *record) {
  uint8_t mod_state = get_mods();
  uint8_t os_mod_state = get_oneshot_mods();
  switch (hbm_key_handedness(keycode)) {
    case 'L':
      lh_mod_state = mod_state & LH_MOD_BITS;
      if (lh_mod_state)
        del_mods(LH_MOD_BITS);
      if (os_mod_state & LH_MOD_BITS)
        del_oneshot_mods(LH_MOD_BITS);
      break;
    case 'R':
      rh_mod_state = mod_state & RH_MOD_BITS;
      if (rh_mod_state)
        del_mods(RH_MOD_BITS);
      if (os_mod_state & RH_MOD_BITS)
        del_oneshot_mods(RH_MOD_BITS);
      break;
  }
}

// Restore any modifiers that were temporarily removed on press.

void hbm_process_handed_mod_release() {
  if (lh_mod_state) {
    lh_mod_state = 0;
    add_mods(lh_mod_state);
  }
  if (rh_mod_state) {
    rh_mod_state = 0;
    add_mods(rh_mod_state);
  }
}

// Returns 'L' or 'R' depending on whether the given key is on the left or
// right side of the keyboard.

char hbm_key_handedness(uint16_t keycode) {
  switch (keycode) {
    case KC_Q:
    case KC_W:
    case KC_F:
    case KC_P:
    case KC_B:
    case KC_A:
    case KC_R:
    case KC_S:
    case KC_T:
    case KC_G:
    case KC_Z:
    case KC_X:
    case KC_C:
    case KC_D:
    case KC_V:
      return 'L';
    case KC_J:
    case KC_L:
    case KC_U:
    case KC_Y:
    case KC_M:
    case KC_N:
    case KC_E:
    case KC_I:
    case KC_O:
    case KC_K:
    case KC_H:
      return 'R';
  }

  return '*';
}
