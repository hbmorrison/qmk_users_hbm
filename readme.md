# hbmorrison userspace

## Introduction

This is a QMK layout designed for the Ferris Sweep keyboard, and potentially
other keyboards, based on Colemak-DH with UK ISO or US symbols.

## Usage

Clone this repository into the `users/hbmorrison/` folder inside the QMK firmware
folder, then run the `install_keymaps.sh` script to install the keymaps in the
correct place under the QMK `keyboards/` folder.

Compile the firmware with UK ISO symbols by running:

```
qmk compile -kb ferris/sweep -km hbmorrison -e CONVERT_TO=rp2040_ce
```

To compile the firmware with US symbols, run:

```
qmk compile -kb ferris/sweep -km hbmorrison_us -e CONVERT_TO=rp2040_ce
```

## Layout

This layout strongly enforces handedness, which means that all modifiers and
layers activated from the left side of the keyboard will only affect the right
side of the keyboard, and vice versa.

### Base Layer

The layout of the base layer uses the standard Colemak-DH layout with some
differences.

### Left Symbol Layer

TBA.

### Right Symbol Layer

TBA.

### Navigation Layer

TBA.

### Number Layer

TBA.

### Function Layer

TBA.

### Controls Layer

TBA.
