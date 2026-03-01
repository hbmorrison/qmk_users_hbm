#include "hbm_core.h"
#include "hbm_keycodes.h"

// Include headers for optional userspace code for QMK features.

#include "hbm_caps_word.h"
#include "hbm_auto_shift.h"
#include "hbm_custom_keys.h"

// Include headers for custom features.

#include "hbm_defer_shift.h"
#include "hbm_dynamic_mods.h"
#include "hbm_handed_mods.h"
#include "hbm_layer_combos.h"

// Layer combo definitions.

#ifdef HBM_LAYER_COMBOS_ENABLE
layer_combo_t layer_combos[] = {
  LAYER_COMBO(LAYER_BIT(LAYER_RSYM) | LAYER_BIT(LAYER_BASE_REXT), LAYER_RSYM_EXT),
};
size_t layer_combos_size_t = sizeof(layer_combos)/sizeof(layer_combo_t);
#endif

// Custom key processing.

bool process_record_user(uint16_t keycode, keyrecord_t *record) {

  // Remove shift modifiers before dealing with key events from the symbol
  // layers. This only changes the state of modifiers and does not issue key
  // presses, so there is no return code to check.

# ifdef HBM_DEFER_SHIFT_ENABLE
  switch (get_highest_layer(layer_state)) {
    case LAYER_LSYM:
    case LAYER_RSYM:
      hbm_defer_shift(record);
  }
# endif

  // Process handed mods. This only changes the state of modifiers and does not
  // issue key presses, so there is no return code to check.

# ifdef HBM_HANDED_MODS_ENABLE
  hbm_process_handed_mods(keycode, record);
# endif

  // Process custom keys. This can issue key taps so the return code needs to be
  // checked.

# ifdef HBM_CUSTOM_KEYS_ENABLE
  if (! hbm_process_custom_keys(keycode, record))
    return false;
# endif

  // Continue processing the key.

  return true;
}

// Call the userspace version of the custom user functions.

layer_state_t layer_state_set_user(layer_state_t state) {

  // Look for layer combos in the new layer state.

# ifdef HBM_LAYER_COMBOS_ENABLE
  state = hbm_process_layer_combos(state);
# endif

  // Clear any remaining auto shifted modifiers when there is a layer change.

# ifdef HBM_AUTO_SHIFT_ENABLE
  hbm_clear_auto_shifted_mods();
# endif

  // Return the layer state.

  return state;
}

bool caps_word_press_user(uint16_t keycode) {
  return hbm_caps_word_press_user(keycode);
}

bool get_custom_auto_shifted_key(uint16_t keycode, keyrecord_t *record) {
  return hbm_get_custom_auto_shifted_key(keycode, record);
}

void autoshift_press_user(uint16_t keycode, bool shifted, keyrecord_t *record) {
  hbm_autoshift_press_user(keycode, shifted, record);
}

void autoshift_release_user(uint16_t keycode, bool shifted, keyrecord_t *record) {
  hbm_autoshift_release_user(keycode, shifted, record);
}
