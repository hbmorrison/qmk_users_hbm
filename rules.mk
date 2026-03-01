# Enable required QMK features.

SEND_STRING_ENABLE = yes

# Compile the userspace code.

ifeq ($(strip $(HBM_CORE_ENABLE)), yes)
  SRC += hbm_core.c
endif

# Define optional userspace features.

ifeq ($(strip $(HBM_BASE_LAYER_BSPC_ENABLE)), yes)
  OPT_DEFS += -DHBM_BASE_LAYER_BSPC_ENABLE
endif

ifeq ($(strip $(HBM_EXTRA_KEYS_ENABLE)), yes)
  OPT_DEFS += -DHBM_EXTRA_KEYS_ENABLE
endif

ifeq ($(strip $(HBM_US_SYMBOLS_ENABLE)), yes)
  OPT_DEFS += -DHBM_US_SYMBOLS_ENABLE
endif

# Compile optional userspace code for QMK features.

ifeq ($(strip $(HBM_AUTO_SHIFT_ENABLE)), yes)
  OPT_DEFS += -DHBM_AUTO_SHIFT_ENABLE
  AUTO_SHIFT_ENABLE = yes
  SRC += hbm_auto_shift.c
endif

ifeq ($(strip $(HBM_CAPS_WORD_ENABLE)), yes)
  OPT_DEFS += -DHBM_CAPS_WORD_ENABLE
  CAPS_WORD_ENABLE = yes
  SRC += hbm_caps_word.c
endif

ifeq ($(strip $(HBM_COMBO_ENABLE)), yes)
  OPT_DEFS += -DHBM_COMBO_ENABLE
  COMBO_ENABLE = yes
  INTROSPECTION_KEYMAP_C = hbm_key_combos.c
endif

# Compile userspace code for custom features.

ifeq ($(strip $(BOOTMAGIC_ENABLE)), yes)
  SRC += hbm_bootmagic.c
endif

ifeq ($(strip $(HBM_CUSTOM_KEYS_ENABLE)), yes)
  OPT_DEFS += -DHBM_CUSTOM_KEYS_ENABLE
  SRC += hbm_custom_keys.c
endif

ifeq ($(strip $(HBM_DEFER_SHIFT_ENABLE)), yes)
  OPT_DEFS += -DHBM_DEFER_SHIFT_ENABLE
  SRC += hbm_defer_shift.c
endif

ifeq ($(strip $(HBM_DYNAMIC_MODS_ENABLE)), yes)
  OPT_DEFS += -DHBM_DYNAMIC_MODS_ENABLE
  SRC += hbm_dynamic_mods.c
endif

ifeq ($(strip $(HBM_HANDED_MODS_ENABLE)), yes)
  OPT_DEFS += -DHBM_HANDED_MODS_ENABLE
  SRC += hbm_handed_mods.c
endif

ifeq ($(strip $(HBM_LAYER_COMBOS_ENABLE)), yes)
  OPT_DEFS += -DHBM_LAYER_COMBOS_ENABLE
  SRC += hbm_layer_combos.c
endif
