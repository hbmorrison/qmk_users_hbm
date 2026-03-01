#pragma once

#include QMK_KEYBOARD_H

// Function declarations.

void hbm_process_handed_mods(uint16_t, keyrecord_t *);

// Define which mods are considered left and right handed.

#define LH_MOD_BITS (MOD_BIT(KC_LSFT)|MOD_BIT(KC_LCTL)|MOD_BIT(KC_LALT)|MOD_BIT(KC_LGUI))
#define RH_MOD_BITS (MOD_BIT(KC_RSFT)|MOD_BIT(KC_RCTL)|MOD_BIT(KC_RALT)|MOD_BIT(KC_RGUI))
