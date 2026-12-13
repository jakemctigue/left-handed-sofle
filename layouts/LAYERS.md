# Layer and combo reference

Generated from `firmware/maltronb_vial/keymap.c`, which is the source of truth. Heatmaps of every layer are in [`heatmaps/`](heatmaps/).

Rows R1–R4 (R3 is the home row), columns C1 (outer pinky) to C6 (inner index reach). Thumbs T1–T5 left to right. `·` = no key, `▽` = falls through to the layer below.

## BASE

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | V | M | . | Y | W | K |
| R2 | L | S | O | I | D | G |
| R3 (home) | R | N | A | E | T | B |
| R4 | F | H | , | U | C | P |

Thumbs: T1 Ctrl (hold) / Win one-shot (tap) · T2 Alt · T3 Shift · T4 Space / hold NUM · T5 Bksp / hold SYM

## NUM

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | Esc | F1 | F2 | F3 | F4 | F5 |
| R2 | Tab | F6 | F7 | F8 | F9 | F10 |
| R3 (home) | F11 | 1 | 2 | 3 | 4 | 5 |
| R4 | F12 | 6 | 7 | 8 | 9 | 0 |

Thumbs: T1 Ctrl · T2 Alt · T3 Shift · T4 hold NAV · T5 hold SYM

## SYM

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | & | ! | + | { | } | $ |
| R2 | * | - | : | [ | ] | @ |
| R3 (home) | # | _ | ( | ) | = | % |
| R4 | \| | < | > | / | \\ | ` |

Thumbs: T1 Win · T2 Alt · T3 Ctrl · T4 hold NAV · T5 ▽

## NAV

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | Esc | Home | UP | End | PGUP | INS |
| R2 | Tab | Left | DOWN | Right | PGDN | Delete |
| R3 (home) | BTN1 | MS_L | MS_D | MS_R | BTN2 | BTN3 |
| R4 | Win | Alt | Ctrl | Shift | hold CFG | Caps Lock |

Thumbs: T1 ▽ · T2 ▽ · T3 ▽ · T4 ▽ · T5 ▽

## CFG

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | QK_BOOT | EE_CLR | RGB_TOG | RGB_MOD | RGB_HUI | RGB_HUD |
| R2 | F1 | F2 | F3 | F4 | RGB_VAI | RGB_VAD |
| R3 (home) | F5 | F6 | F7 | F8 | RGB_SAI | RGB_SAD |
| R4 | F9 | F10 | F11 | F12 | GAMETOG | CATTOG |

Thumbs: T1 ▽ · T2 ▽ · T3 ▽ · T4 ▽ · T5 ▽

## CAT

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | · | · | · | · | · | · |
| R2 | · | · | · | · | · | · |
| R3 (home) | · | · | · | · | · | · |
| R4 | · | · | · | · | · | CATTOG |

Thumbs: T1 · · T2 · · T3 · · T4 · · T5 ·

## GAME

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | Esc | 1 | 2 | 3 | 4 | 5 |
| R2 | Tab | Q | W | E | R | T |
| R3 (home) | Shift | A | S | D | F | G |
| R4 | Ctrl | Z | X | C | V | Y |

Thumbs: T1 GAMETOG · T2 Alt · T3 Space · T4 Enter · T5 Bksp

## NUMPAD

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | NUM | PSLS | PAST | PMNS | PSCR | PAUS |
| R2 | P7 | P8 | P9 | PPLS | PGUP | PGDN |
| R3 (home) | P4 | P5 | P6 | PENT | Home | End |
| R4 | P1 | P2 | P3 | PDOT | Delete | INS |

Thumbs: T1 P0 · T2 Shift · T3 Ctrl · T4 Space / hold NUM · T5 Bksp / hold SYM

## OPRS

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | + | - | * | / | % | OP_POW |
| R2 | = | OP_EQEQ | OP_NEQ | < | > | OP_LE |
| R3 (home) | OP_AND | OP_OR | ! | & | \| | ^ |
| R4 | OP_LSH | OP_RSH | ~ | OP_FDIV | OP_WALRUS | OP_AT |

Thumbs: T1 OP_ARROW · T2 OP_DCOL · T3 OP_INC · T4 OP_DEC · T5 ▽

## BASE combos

Press both keys within 35 ms. The two layer toggles fire only after both thumbs are held for 0.5 s with no other key; a quicker press types the two keys as usual.

| Output | Keys |
|---|---|
| ; | W + K |
| Z | V + M |
| Q | C + P |
| X | F + H |
| J | T + B |
| ' | , + U |
| Enter | D + T |
| ? | , + C |
| " | Y + W |
| `()` (cursor placed inside) | W + D |
| Tab | G + B |
| Esc | V + . |
| / | Y + G |
| `[]` (cursor placed inside) | B + P |
| `{}` (cursor placed inside) | V + L |
| Ctrl+Space | Y + K |
| `<>` (cursor placed inside) | K + G |
| Enter | Space / hold NUM + Bksp / hold SYM |
| . | Shift + Space / hold NUM |
| Toggle OPRS layer (hold both 0.5 s) | Ctrl (hold) / Win one-shot (tap) + Space / hold NUM |
| Toggle NUMPAD layer (hold both 0.5 s) | Ctrl (hold) / Win one-shot (tap) + Bksp / hold SYM |
