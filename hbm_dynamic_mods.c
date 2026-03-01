#include "hbm_dynamic_mods.h"

// Implements dynamic modifiers that turn into oneshot modifiers if the key is
// released without another key being pressed. Each dynamic modifier key
// requires a state to be defined, e.g.:
//
// #include "dynamic_mods.h"
//
// enum {
//   DM_LSFT = SAFE_RANGE,
//   DM_LCTL
// }
//
// static dynamic_mod dm_lsft = DYNAMIC_MOD(DM_LSFT, MOD_BIT(KC_LSFT));
// static dynamic_mod dm_lctl = DYNAMIC_MOD(DM_LCTL, MOD_BIT(KC_LCTL));
//
// Then the state of each dynamic modifier must be updated in response to each
// new key record that arrives, to determine whether a modifier should be set at
// that time, e.g.:
//
// bool process_record_user(uint16_t keycode, keyrecord_t *record) {
//
//   process_dynamic_mod(keycode, record, &dm_lctl);
//   process_dynamic_mod(keycode, record, &dm_lalt);

// Declare internal functions.

void dynamic_mod_pressed(uint16_t keycode, keyrecord_t *record, dynamic_mod *dm);
void dynamic_mod_released(uint16_t keycode, keyrecord_t *record, dynamic_mod *dm);
void other_key_press_action(uint16_t keycode, keyrecord_t *record, dynamic_mod *dm);

// Decide how the keycode that is currently being processed will affect the
// given dynamic mod.

void process_dynamic_mod(uint16_t keycode, keyrecord_t *record, dynamic_mod *dm) {
  if (is_dynamic_mod_key(keycode)) {
    if (keycode == dm->keycode) {

      // Manage the dynamic mod key itself.

      if (record->event.pressed)
        dynamic_mod_pressed(keycode, record, dm);
      else
        dynamic_mod_released(keycode, record, dm);
    }
  } else {

    // Process how the other key press will impact this dynamic mod.

    if (record->event.pressed)
      other_key_press_action(keycode, record, dm);
  }
}

// Act on the dynamic mod key being pressed.

void dynamic_mod_pressed(uint16_t keycode, keyrecord_t *record, dynamic_mod *dm) {
  add_mods(dm->modbit);
  dm->state = DM_PRESSED;
}

// Act on the dynamic mod key being released based on the state that the
// dynamic mod is in.

void dynamic_mod_released(uint16_t keycode, keyrecord_t *record, dynamic_mod *dm) {
  switch (dm->state) {
    case DM_INTERRUPTED:

      // If the dynamic mod has been interrupted by another key press before it
      // has been released, remove the mod bit and mark the dynamic mod as
      // inactive.

      del_mods(dm->modbit);
      dm->state = DM_INACTIVE;
      break;
    case DM_PRESSED:

      // If the dynamic mod is still in the pressed state, then the modifier
      // that was set has not been used by another key press. In this case, set
      // a oneshot modifier.

      del_mods(dm->modbit);
      add_oneshot_mods(dm->modbit);
      dm->state = DM_ONESHOT;
      break;
    default:
  }
}

// Process other non dynamic mod keys being pressed while this dynamic mod is
// active.

void other_key_press_action(uint16_t keycode, keyrecord_t *record, dynamic_mod *dm) {
  switch (dm->state) {
    case DM_PRESSED:

      // If the pressed key is a cancel key, remove the modifier and revert the
      // state of the dynamic mod.

      if (is_dynamic_mod_cancel_key(keycode)) {
         del_mods(dm->modbit);
         dm->state = DM_INACTIVE;
         return;
      }

      // Only mark the dynamic mod as interrupted if the pressed key is not
      // being ignored.

      if (! is_dynamic_mod_ignored_key(keycode))
        dm->state = DM_INTERRUPTED;
      break;
    case DM_ONESHOT:
      if (get_oneshot_mods() & dm->modbit) {

        // If the dynamic mod has set a oneshot modifier and the pressed key is
        // a cancel key, remove the oneshot modifier before the cancel key is
        // processed itself.

        if (is_dynamic_mod_cancel_key(keycode))
          del_oneshot_mods(dm->modbit);
      } else {

        // If the oneshot modifier is not set then it has been used and the
        // dynamic mod state can be reset.

        dm->state = DM_INACTIVE;
      }
      break;
    default:
  }
}
