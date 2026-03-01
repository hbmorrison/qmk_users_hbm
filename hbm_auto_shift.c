#include QMK_KEYBOARD_H

#include "hbm_auto_shift.h"
#include "hbm_keycodes.h"

// Declare internal functions.

bool hbm_auto_shifted_symbols(uint16_t, keyrecord_t *);
bool hbm_auto_shifted_mods(uint16_t, keyrecord_t *);
bool hbm_auto_shifted_special_cases(uint16_t, keyrecord_t *);

// When a particular modifier key is auto shifted, the modifier's mod bit is
// added to this bitmask and subsequently removed when the modifier key is
// released.

static uint8_t auto_shifted_mods = 0;

// Remove any auto shifted modifiers that are currently set. There are cases
// that can produce hanging modifiers if keys are released in an unexpected
// order. To stop this from happening, call hbm_clear_auto_shifted_mods() from
// layer_state_set_user() so that any auto shifted modifiers are removed on any
// layer change.

void hbm_clear_auto_shifted_mods() {
  if (auto_shifted_mods) {
    del_mods(auto_shifted_mods);
    auto_shifted_mods = 0;
  }
}

// Auto shift additional keys. Note that number and symbol auto shifts are
// disabled in config.h so these keys are the only non-alpha keys that will be
// auto shifted.

bool hbm_get_custom_auto_shifted_key(uint16_t keycode, keyrecord_t *record) {
  if (hbm_auto_shifted_symbols(keycode, record))
    return true;
  if (hbm_auto_shifted_mods(keycode, record))
    return true;
  if (hbm_auto_shifted_special_cases(keycode, record))
    return true;
  return false;
}

// Auto shift the symbol keys on the base layer so that symbols in other layers
// can have auto shift disabled by defining NO_AUTO_SHIFT_SYMBOLS in the
// config.h file.

bool hbm_auto_shifted_symbols(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case KC_COMM:
    case KC_DOT:
    case KC_SLSH:
      return true;
  }
  return false;
}

// Auto shift the modifier keys to set a oneshot modifier if they are not held.

bool hbm_auto_shifted_mods(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case HBM_LSFT:
    case HBM_LCTL:
    case HBM_LALT:
    case HBM_LGUI:
    case HBM_RSFT:
    case HBM_RCTL:
    case HBM_RALT:
    case HBM_RGUI:
      return true;
  }
  return false;
}

// Special cases that work using auto shift.

bool hbm_auto_shifted_special_cases(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {

    // Allow shifting of braces, parentheses and curly braces to issue [],() or
    // {} with the cursor moved back in between them.

    case KC_LBRC:
    case KC_LPRN:
    case KC_LCBR:
      return true;

    // Allow shifting of tilde to issue an SSH suspend sequence.

#   ifdef HBM_US_SYMBOLS_ENABLE
    case KC_TILD:
#   else
    case KC_PIPE:
#   endif
      return true;
  }
  return false;
}

// Process a key press for customised auto shift keys.

void hbm_autoshift_press_user(uint16_t keycode, bool shifted, keyrecord_t *record) {
  switch (keycode) {

    // Customise the behaviour of modifier keys to set a modifier if the key is
    // held (shifted) or a oneshot modifier if the key is tapped. The oneshot
    // modifier is set on key release below.

    case HBM_LSFT:
    case HBM_LCTL:
    case HBM_LALT:
    case HBM_LGUI:
    case HBM_RSFT:
    case HBM_RCTL:
    case HBM_RALT:
    case HBM_RGUI:
      if (shifted) {
        auto_shifted_mods |= MOD_BIT(keycode);
        add_mods(MOD_BIT(keycode));
      }
      break;

    // When the left brace, parenthesis and curly brace is shifted, a pair of
    // open and closed keycodes are issued, followed by a left keycode to put
    // the cursor between them.

    case KC_LBRC:
    case KC_LPRN:
    case KC_LCBR:
      if (shifted) {
        tap_code16(keycode);
        tap_code16(keycode + 1);
        tap_code16(KC_LEFT);
      } else {
        register_code16(keycode);
      }
      break;

    // When the tilde character is shifted, issue the SSH suspend sequence.

#   ifdef HBM_US_SYMBOLS_ENABLE
    case KC_TILD:
#   else
    case KC_PIPE:
#   endif
      if (shifted) {
        tap_code16(KC_ENT);
        tap_code16(keycode);
        tap_code16(RCTL(KC_Z));
      } else {
        register_code16(keycode);
      }
      break;

    // By default, add a weak shift modifier and only register the lower eight
    // bits of the keycode if the key is retro shifted - removing the upper
    // eight bits that mod tap uses - so that retro shift will work correctly.

    default:
      if (shifted)
        add_weak_mods(MOD_BIT(KC_LSFT));
      register_code16((IS_RETRO(keycode)) ? keycode & 0xFF : keycode);
  }
}

// Process the key release for customised auto shift keys.

void hbm_autoshift_release_user(uint16_t keycode, bool shifted, keyrecord_t *record) {
  switch (keycode) {

    // Release the customised modifier keys if they have been held or set a
    // oneshot modifier if they have been tapped.

    case HBM_LSFT:
    case HBM_LCTL:
    case HBM_LALT:
    case HBM_LGUI:
    case HBM_RSFT:
    case HBM_RCTL:
    case HBM_RALT:
    case HBM_RGUI:
      if (shifted) {

        // This clears only the mod bit associated with the modifier key from
        // the auto shifted mods.

        auto_shifted_mods &= ~(1 << MOD_BIT(keycode));
        del_mods(MOD_BIT(keycode));
      } else {

        // If the modifier key was not shifted then it was a tap, so we issue a
        // oneshot modifier here.

        set_oneshot_mods(MOD_BIT(keycode));
      }
      break;

    // Release the key if these special cases were not shifted.

    case KC_LBRC:
    case KC_LPRN:
    case KC_LCBR:
#   ifdef HBM_US_SYMBOLS_ENABLE
    case KC_TILD:
#   else
    case KC_PIPE:
#   endif
      if (! shifted)
        unregister_code16(keycode);
      break;

    // Only unregister the lower eight bits of the keycode if the key is retro
    // shifted - removing the upper eight bits that mod tap uses - so that retro
    // shift will work correctly.

    default:
      unregister_code16((IS_RETRO(keycode)) ? keycode & 0xFF : keycode);
  }
}
