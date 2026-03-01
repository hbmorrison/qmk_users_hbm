#include "hbm_defer_shift.h"

// Stores the state of the shift modifiers during a key event.

static uint8_t deferred_shift_mods = 0;

// Store shift modifiers and remove them when a key is pressed, then restore
// them when the key is released.

void hbm_defer_shift(keyrecord_t *record) {
  if (record->event.pressed) {

    // Store the shift modifiers then remove them.

    deferred_shift_mods = get_mods() & MOD_MASK_SHIFT;
    del_mods(MOD_MASK_SHIFT);

    // Remove any oneshot shift modifiers. These are not stored because they are
    // considered spent by the current key press, even though they are not
    // applied.

    del_oneshot_mods(MOD_MASK_SHIFT);
  } else {

    // Restore the shift modifiers that were present when the key was pressed.

    if (deferred_shift_mods) {
      add_mods(deferred_shift_mods);
      deferred_shift_mods = 0;
    }
  }
}
