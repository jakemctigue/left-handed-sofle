# left-handed-sofle

A one-handed typing setup on the left half of a Sofle Choc: QMK firmware, a browser-based trainer, layer specs, and the analysis behind the layout.

The base layer is optimized for English, for a hand with strong, trained pinky and ring fingers. Every letter, punctuation mark, number, symbol and navigation key is reachable with one hand.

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
| `firmware/build/` | Prebuilt `.uf2` of the current firmware |
| `trainer/index.html` | Adaptive layout and combo trainer. Open it in any browser; progress saves in that browser. |
| `layouts/heatmaps/` | Vector heatmap of every layer: how often each key is used, same-finger repeats, and every combo |
| `layouts/LAYERS.md` | Every layer and combo, generated from `keymap.c` (the source of truth) |
| `layouts/per-key-reference.html` | Searchable lookup: where any character or command lives |
| `analysis/` | The optimizer, its model, and the results behind this layout |

## Base layer

```
      C1  C2  C3  C4  C5  C6
     pnk pnk rng mid idx idx
R1    V   M   .   Y   W   K
R2    L   S   O   I   D   G
R3    R   N   A   E   T   B     ← home (fingers rest on N A E T)
R4    F   H   ,   U   C   P

Thumbs:  T1 Ctrl (hold) / Win (tap)   T2 Alt   T3 Shift   T4 Space / hold NUM   T5 Bksp / hold SYM
```

![Base layer heatmap and combos](layouts/heatmaps/base.svg)

## Combos

Press both keys within 35 ms. Every combo sits on a key pair that English almost never types back to back, so fast rolls don't misfire.

**Letters and punctuation**

| Output | Keys | | Output | Keys |
|---|---|---|---|---|
| `'` | , + U | | `?` | , + C |
| J | T + B | | `"` | Y + W |
| Q | C + P | | `/` | Y + G |
| X | F + H | | `;` | W + K |
| Z | V + M | | | |

**Pairs, editing and control**

| Output | Keys | | Output | Keys |
|---|---|---|---|---|
| `()` (cursor inside) | W + D | | Enter | D + T |
| `[]` (cursor inside) | B + P | | Tab | G + B |
| `{}` (cursor inside) | V + L | | Esc | V + . |
| `<>` (cursor inside) | K + G | | Ctrl+Space | Y + K |

**Thumb chords:** T4+T5 → Enter, T3+T4 → `.`

**Layer toggles (hold both thumbs 0.5 s):** T1+T4 → operator layer on/off, T1+T5 → numpad on/off. They need both thumbs held together for half a second with no other key, so fast typing can't trip them; a quicker press types the two keys as usual.

`:` is Shift plus the `;` combo, or hold T5 and press R2 C3.

## Modifiers

| Key | How |
|---|---|
| Ctrl | Hold T1 |
| Windows | Tap T1, then the key (Win+E = tap T1, E). Tap T1 twice for the Start menu. |
| Alt | Hold T2 |
| Shift | Hold T3 |

Undo, copy, paste, cut and select-all are Ctrl (hold T1) plus Z, C, V, X or A.

## Symbol layer (hold T5)

The symbol layer was placed by measured frequency in code. It also keeps symbols often typed together, such as `()`, `):` and `_=`, off the same finger.

```
 &  !  +  {  }  $
 *  -  :  [  ]  @
 #  _  (  )  =  %    ← home
 |  <  >  /  \  `
```

`^` and `~` are on the operator layer.

![Symbol layer heatmap](layouts/heatmaps/sym.svg)

## Layers and how to reach them

| Layer | How |
|---|---|
| NUM (digits, F-keys) | Hold T4 |
| SYM (symbols) | Hold T5 |
| NAV (arrows, Home/End, Del, Caps, mouse) | Hold T5, then also hold T4 |
| CFG (boot, RGB) | From NAV, also hold R4 C5 |
| OPRS (code operators) | Hold T1 + T4 together for 0.5 s (toggle) |
| NUMPAD | Hold T1 + T5 together for 0.5 s (toggle) |
| GAME | Hold `.` + `Y` for 0.5 s, or from CFG (toggle) |
| CAT (status only) | Hold Ctrl+Alt+Shift for 0.5 s |

To leave any toggled layer, long-press the encoder button (a short press is Mute). Heatmaps of all layers are in [`layouts/heatmaps/`](layouts/heatmaps/).

## Flash

1. Put the keyboard into bootloader mode (see below). A drive named `RPI-RP2` appears.
2. Copy `firmware/build/sofle_choc_maltronb_vial_promicro_rp2040.uf2` onto that drive. The keyboard reboots into the new firmware on its own.

### Bootloader mode

**From the keyboard:**

1. Hold T5.
2. While holding T5, also hold T4. This opens NAV.
3. While holding both, also hold R4 C5. This opens CFG.
4. Tap R1 C1 (top-left key). That key is `QK_BOOT` on CFG.

**If the keymap is broken:** unplug the cable, hold the top-left key (R1 C1), and plug it back in. This is QMK bootmagic. It also clears saved settings such as RGB.

### Build it yourself

Use the [vial-qmk](https://github.com/vial-kb/vial-qmk) tree; Vial and VIA are disabled in `rules.mk`:

```sh
cp -r firmware/maltronb_vial <qmk>/keyboards/sofle_choc/keymaps/
qmk compile -kb sofle_choc -km maltronb_vial -e CONVERT_TO=promicro_rp2040
```

## Trainer

`trainer/index.html` is a single self-contained page. It covers:

- An adaptive drill that weights your weakest combos
- Five learning phases, which you can pick freely. Phase 1 drills the home row; phase 3 introduces combos one at a time: `'` → X → J → Q → Z → `;`.
- Separate NUM and SYM map trainers
- Per-character timing bars and an error breakdown
- Spaced repetition of missed words
- Blind mode
- A daily goal

Progress is stored in the browser's `localStorage`; **Export data** backs it up. When the layout changes, per-key statistics reset once, because timings from the old layout no longer apply. Daily goal and history are kept.

## How the layout was chosen

[`analysis/`](analysis/README.md) scores layouts on English prose and searches for the best one with simulated annealing. On English prose:

| | Original layout | This layout |
|---|---|---|
| Same-finger letter pairs | 15.4% | 3.3% |
| Pairs that can misfire a combo | 5.8% | 0.09% |
| Key presses on the home row | 36% | 35% |

## License

GPL-2.0-or-later, as with QMK.
