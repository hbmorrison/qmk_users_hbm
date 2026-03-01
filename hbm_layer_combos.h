#pragma once

#include QMK_KEYBOARD_H

// Layer combo.

typedef struct layer_combo_t {
    layer_state_t mask;
    layer_state_t layer;
} layer_combo_t;

// Function declarations.

layer_state_t hbm_process_layer_combos(layer_state_t);

// Convert a layer into its bit in the layer mask.

#define LAYER_BIT(code) (1 << ((code) & 0x7f))

// Create a layer combo.

#define LAYER_COMBO(m, l) { \
  .mask  = (m),             \
  .layer = (l)              \
}
