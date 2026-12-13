# left-handed-sofle

A one-handed typing setup on the left half of a Sofle Choc: QMK firmware, a browser-based combo trainer, and full layer specs.

All 26 letters, punctuation, numbers, symbols, navigation and editing are reachable from one hand. Letters not on the base layer come from two-key combos.

## Hardware

- Sofle Choc, left half only, used standalone (`MASTER_LEFT`)
- Pro Micro RP2040 (built with `CONVERT_TO=promicro_rp2040`)
- 29 switches plus a rotary encoder
- SSD1306 128×32 OLED, rotated 270°
- Per-key RGB (WS2812)

## What's in the repo

| Path | Contents |
|---|---|
| `firmware/maltronb_vial/` | `keymap.c`, `config.h`, `rules.mk`: the QMK keymap folder |
| `firmware/keyboard.json.reference` | The `sofle_choc` keyboard definition the firmware was built against |
| `trainer/index.html` | Adaptive combo and layout trainer. Open it in any browser; progress saves in that browser. |
| `layouts/LAYERS.md` | Every layer and all 32 combos, generated from `keymap.c` (the source of truth) |
| `layouts/per-key-reference.html` | Look up where any character lives |
| `layouts/diagrams/` | SVG diagrams of each layer |
| `analysis/` | Layout scoring tool, results, and two candidate improvements |

## Base layer

```
      C1  C2  C3  C4  C5  C6
R1    ;   B   W   F   G   Y
R2    ,   D   L   S   H   I
R3    '   A   E   T   N   O    ← home (fingers rest on A E T N)
R4    .   P   M   C   R   U

Thumbs:  T1 Ctrl   T2 Alt   T3 Shift   T4 Space/hold NUM   T5 Bksp/hold SYM
```

Letter combos (press both keys within 35 ms):

- V = A+E
- K = E+N
- X = S+H
- J = H+I
- Z = .+P
- Q = ;+B

The full combo list (Enter, Tab, Esc, brackets, copy/paste, arrows and more) is in [`layouts/LAYERS.md`](layouts/LAYERS.md).

## Layers and how to reach them

| Layer | How |
|---|---|
| NUM (digits, F-keys) | Hold T4 |
| SYM (symbols) | Hold T5 |
| NAV (arrows, mouse) | Hold T5, then also hold T4 |
| CFG (boot, RGB, F-keys) | From NAV, also hold R4 C5 |
| OPRS (code operators) | Tap T4 four times (toggle) |
| NUMPAD | Tap T5 four times, or hold T4+T5 for 0.5 s (toggle) |
| GAME | Tap Ctrl four times, or hold `.`+`Y` for 0.5 s (toggle) |
| WIN | Tap Alt four times (toggle) |
| CAT (status only) | Hold Ctrl+Alt+Shift for 0.5 s |

To leave any toggled layer, long-press the encoder.

## Build

Build with the [vial-qmk](https://github.com/vial-kb/vial-qmk) tree (Vial and VIA are disabled in `rules.mk`, so upstream QMK should also work):

```sh
cp -r firmware/maltronb_vial <qmk>/keyboards/sofle_choc/keymaps/
qmk compile -kb sofle_choc -km maltronb_vial -e CONVERT_TO=promicro_rp2040
```

This produces `sofle_choc_maltronb_vial_promicro_rp2040.uf2`. A prebuilt copy of the current firmware is in [`firmware/build/`](firmware/build/).

## Flash

1. Put the keyboard into bootloader mode (see below). A drive named `RPI-RP2` appears.
2. Copy the `.uf2` file onto that drive. The keyboard reboots into the new firmware on its own.

### Getting into bootloader mode

**From the keyboard:**

1. Hold T5.
2. While holding T5, also hold T4. This opens NAV.
3. While holding both, also hold R4 C5 (the `R` key position). This opens CFG.
4. Tap R1 C1 (the `;` key position). That key is `QK_BOOT` on CFG.

**If the keymap is broken:** unplug the USB cable, hold R1 C1 (top-left key), and plug it back in. This is QMK bootmagic. It also clears saved settings such as RGB.

## Trainer

`trainer/index.html` is a single self-contained page. Features:

- An adaptive drill that weights your weakest combos
- Five learning phases, which you can pick freely
- Separate NUM and SYM map trainers
- Per-character timing bars and an error breakdown
- Spaced repetition of missed words
- Blind mode
- A daily goal

Progress is stored in the browser's `localStorage`. Use **Export data** to back it up or move it to another browser.

## Layout analysis

The current layout was designed by frequency and intuition, not by measurement. [`analysis/`](analysis/README.md) scores it on English prose and code.

The two biggest costs it finds:

- About 15% of letter pairs are same-finger bigrams, mostly because I and O share the index finger's stretch column.
- About 5.7% of letter pairs collide with a combo. E+N, E+T and T+N are the worst.

The analysis also offers two candidates:

- A **light-touch** version with three changes, which cuts same-finger pairs to about 8.5%.
- A **fully re-optimized** layout, at about 4%.

Neither candidate is in the firmware yet.

## License

GPL-2.0-or-later, as with QMK.
