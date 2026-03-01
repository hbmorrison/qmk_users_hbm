#include "hbm_custom_keys.h"
#include "hbm_keycodes.h"

// True if alt tabbing is under way.

static bool alt_tab_state = false;

// Process custom keys.

bool hbm_process_custom_keys(uint16_t keycode, keyrecord_t *record) {

  // Process alt tabbing.

  switch (keycode) {

    // Apply a oneshot shift modifiers in the case of PREV_WIN so that the tab
    // key that is issued will be shifted.

    case HBM_PREV_WIN:
      if (record->event.pressed)
        set_oneshot_mods(MOD_BIT(KC_LSFT));

    // There is no break statement here so control will flow into the following
    // case statement. In effect, both PREV_WIN and NEXT_WIN are processed
    // below.

    case HBM_NEXT_WIN:
      if (record->event.pressed) {

        // When the alt tab key is first pressed, register the alt modifier.

        if (! alt_tab_state) {
          alt_tab_state = true;
          register_code(KC_LALT);
        }

        // Tap the tab key every time the alt_tab key is pressed and tell
        // process_record_user() that no further processing is required.

        tap_code(KC_TAB);
        return false;
      }
    default:

      // If another key is pressed when alt tab is active, unregister the alt
      // modifier and deactivate alt tab.

      if (record->event.pressed && alt_tab_state) {
        alt_tab_state = false;
        unregister_code(KC_LALT);
      }
  }

  // Process macros.

  if (record->event.pressed) {
    switch (keycode) {

      // Send esc then colon to enter into Vim command mode.

      case HBM_VIM_CMD:
        tap_code16(KC_ESC);
        wait_ms(100);
        tap_code16(KC_COLN);
        return false;

      // Send the SSH suspend sequence.

      case HBM_SSH_SUSP:
        tap_code16(KC_ENT);
#       ifdef HBM_US_SYMBOLS_ENABLE
        tap_code16(KC_TILD);
#       else
        tap_code16(KC_PIPE);
#       endif
        tap_code16(RCTL(KC_Z));
        return false;
    }
  }

  // Continue processing the key.

  return true;
}
