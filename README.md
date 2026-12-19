# XIAO48

A hand-wired 4×12 ortholinear keyboard on a Seeed Studio XIAO (SAMD21), running [ZMK](https://zmk.dev).

The XIAO has only 11 GPIO pins, so the 48 keys use a **duplex matrix**: 4 rows + 6 shared column wires = 10 pins, with every other column's diode reversed. ZMK reads it with its charlieplex scanner.

- **Layer reference (PDF):** [docs/XIAO48-layers.pdf](docs/XIAO48-layers.pdf)
- **Wiring diagrams:** [docs/full-keyboard-wiring.png](docs/full-keyboard-wiring.png), [docs/full-keyboard-diodes-on-columns.png](docs/full-keyboard-diodes-on-columns.png)
- **Firmware:** [firmware/xiao48.uf2](firmware/xiao48.uf2)

## Pins

| Pin | Use |
|---|---|
| D0–D3 | Rows 1–4 |
| D4–D9 | Column pairs 1+2, 3+4, … 11+12 |
| D10 | spare |

## Flashing

1. Enter flashing mode: **Fn + Flash** (row 3, second key from the right), or short the RST pads twice quickly.
2. Copy the firmware to the drive that appears:
   ```
   cp -X firmware/xiao48.uf2 /Volumes/ARDUINO/
   ```
   If macOS says the disk isn't readable, write it raw instead (check the disk number with `diskutil list external` first):
   ```
   sudo dd if=firmware/xiao48.uf2 of=/dev/rdiskN bs=512
   ```

## Layers

- **QWERTY** (default) and **Colemak** (Fn + 2nd key of row 3; Fn + 1st key goes back).
- **Lower**: hold the key left of Space (tap = Space). Arrows on I J K L, Enter on `;`.
- **Raise**: hold the key right of Space (tap = Space). Numbers and symbols, Enter on `;`.
- **Fn**: F1–F12, media keys, layout switching, Reset, Flash. **Fn + L** types the Lower/Raise/Fn layers as text.

## Building

```
west build -b seeeduino_xiao//zmk zmk/app -- \
  -DSHIELD=xiao48 \
  -DZMK_CONFIG=$PWD/config \
  -DZMK_EXTRA_MODULES=$PWD/modules/uf2-reboot
```

`modules/uf2-reboot` makes ZMK's `&bootloader` key enter the XIAO SAMD21's UF2 bootloader (ZMK alone only restarts the board).
