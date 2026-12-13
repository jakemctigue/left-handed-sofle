# Layer and combo reference

Generated from `firmware/maltronb_vial/keymap.c`, which is the source of truth; the SVG diagrams are visual aids.

Rows R1–R4 (R3 is the home row), columns C1 (outer pinky) to C6 (inner index reach). Thumbs T1–T5 left to right. `·` = no key, `▽` = falls through to the layer below.

## BASE

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | ; | B | W | F | G | Y |
| R2 | , | D | L | S | H | I |
| R3 (home) | ' | A | E | T | N | O |
| R4 | . | P | M | C | R | U |

Thumbs: T1 Ctrl · T2 Alt · T3 Shift · T4 Space / hold NUM · T5 Bksp / hold SYM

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
| R1 | ( | [ | { | < | > | ) |
| R2 | " | ` | \\ | / | \| | ? |
| R3 (home) | ! | @ | # | $ | % | ^ |
| R4 | + | - | * | = | _ | ~ |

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

## WIN

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | W_SET_APPS | W_SET_UPDATE | W_SET_NET | W_SET_BT | W_SET_DISPLAY | W_SET_ABOUT |
| R2 | W_NCPA | W_MMSYS | W_POWERCFG | W_TIMEDATE | W_INETCPL | W_APPWIZ |
| R3 (home) | W_COMPMGMT | W_SERVICES | W_TASKMGR | W_DEVMGMT | W_EVENTVWR | W_TASKSCHD |
| R4 | W_GPEDIT | W_SECPOL | W_WF | W_DSA | W_GPMC | W_DNSMGMT |

Thumbs: T1 Ctrl · T2 Alt · T3 Shift · T4 WINTOG · T5 WINTOG

## OPRS

| | C1 | C2 | C3 | C4 | C5 | C6 |
|---|---|---|---|---|---|---|
| R1 | + | - | * | / | % | OP_POW |
| R2 | = | OP_EQEQ | OP_NEQ | < | > | OP_LE |
| R3 (home) | OP_AND | OP_OR | ! | & | \| | ^ |
| R4 | OP_LSH | OP_RSH | ~ | OP_FDIV | OP_WALRUS | OP_AT |

Thumbs: T1 OP_ARROW · T2 OP_DCOL · T3 OP_INC · T4 OP_DEC · T5 ▽

## BASE combos

Press both keys within 35 ms.

| Output | Keys |
|---|---|
| Tab | D + L |
| Esc | ; + , |
| Enter | E + T |
| Delete | M + C |
| Caps Lock | ' + A |
| Bksp | L + S |
| K | E + N |
| J | H + I |
| Q | ; + B |
| X | S + H |
| V | A + E |
| Z | . + P |
| Ctrl+Z | P + M |
| Ctrl+C | C + R |
| Ctrl+V | R + U |
| Ctrl+X | M + R |
| Ctrl+A | . + M |
| `()` (cursor placed inside) | B + D |
| `[]` (cursor placed inside) | W + L |
| `{}` (cursor placed inside) | F + S |
| `<>` (cursor placed inside) | G + H |
| Home | B + L |
| End | G + I |
| Left | T + N |
| Right | E + O |
| Ctrl+Space | ' + O |
| Enter | Space / hold NUM + Bksp / hold SYM |
| . | Shift + Space / hold NUM |
| ? | W + F |
| " | B + W |
| : | F + G |
| / | G + Y |
