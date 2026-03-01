#pragma once

#include QMK_KEYBOARD_H

// Function declarations.

void hbm_clear_auto_shifted_mods(void);
bool hbm_get_custom_auto_shifted_key(uint16_t, keyrecord_t *);
void hbm_autoshift_press_user(uint16_t, bool, keyrecord_t *);
void hbm_autoshift_release_user(uint16_t, bool, keyrecord_t *);
