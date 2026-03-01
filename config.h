#pragma once

// Set the tapping term.

#define TAPPING_TERM 180

// Increase the combo term slightly.

#define COMBO_TERM 60

// Keep the auto shift timeout in line with the tapping term.

#define AUTO_SHIFT_TIMEOUT 150

// Reduce the caps word timeout.

#define CAPS_WORD_IDLE_TIMEOUT 6000

// Enable permissive hold.

#define PERMISSIVE_HOLD

// Do not auto shift numbers or symbols by default.

#define NO_AUTO_SHIFT_NUMERIC
#define NO_AUTO_SHIFT_SYMBOLS

// Enable key repeat behaviour for auto shifted keys that are shifted.

#define AUTO_SHIFT_REPEAT

// Enable tap-hold keys.

#define RETRO_SHIFT 500

// Layout macro for ferris sweep that allows preprocessor substitutions.

#define LAYOUT_ferris_sweep(...) LAYOUT_split_3x5_2(__VA_ARGS__)
#define LAYOUT_zilpzalp(...) LAYOUT(__VA_ARGS__)
