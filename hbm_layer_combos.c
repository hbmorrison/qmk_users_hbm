#include "hbm_layer_combos.h"

// Declare internal functions.

layer_combo_t* hbm_layer_combo_get(uint16_t);

// External variables defined in the keymap.

extern layer_combo_t layer_combos[];
extern size_t layer_combos_size_t;

// Looks in the given layer state for any layer combos that might apply. If one
// is found, the layer state is modified before being returned.

layer_state_t hbm_process_layer_combos(layer_state_t state) {
  uint16_t largest_index = 0;
  layer_state_t largest_mask = 0;

  // Find the largest layer combo mask that matches the current layer state.

  for (uint16_t index = 0; index < layer_combos_size_t; ++index) {

    // Get the next combo.

    layer_combo_t *combo = hbm_layer_combo_get(index);

    // If the combo's mask matches the current layer state, save the mask and
    // the current index, but only if the mask is larger than any mask that has
    // already been found.

    if (combo && state & combo->mask) {
      if (combo->mask > largest_mask) {
        largest_mask = combo->mask;
        largest_index = index;
      }
    }
  }

  // If a matching layer mask was found, remove the mask from the current layer
  // state, and add the layer bit associated with the layer combo instead.

  if (largest_mask) {
    layer_combo_t *largest_combo = hbm_layer_combo_get(largest_index);

    // Deactivate all of the layers in the layer combo mask.

    state &= ~(largest_combo->mask);

    // Activate the layer defined in the layer combo.

    state |= LAYER_BIT(largest_combo->layer);
  }

  // Return the potentially modified state.

  return state;
}

// Get the layer combo at the given index.

layer_combo_t* hbm_layer_combo_get(uint16_t index) {
  return index < layer_combos_size_t ? &layer_combos[index] : NULL;
}
