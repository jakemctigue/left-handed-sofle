// Copyright 2026 — Sofle Choc Maltron-B
// SPDX-License-Identifier: GPL-2.0-or-later
// Pure QMK, left-half standalone, Pro Micro RP2040
// No Vial, no tap dance

#include QMK_KEYBOARD_H

// ─── Layers ───────────────────────────────────────────────────
enum layers { _BASE=0, _NUM, _SYM, _NAV, _CFG, _CAT, _GAME, _NUMPAD, _WIN, _OPRS };

// ─── Custom keycodes ──────────────────────────────────────────
enum custom_keycodes {
    CK_ENC = SAFE_RANGE,
    CK_GAMETOG,
    CK_CATTOG,
    CK_NUMPADTOG,
    CK_WINTOG,
    // Windows admin macros (stock Windows 11)
    CK_W_COMPMGMT, CK_W_SERVICES, CK_W_DEVMGMT, CK_W_DISKMGMT,
    CK_W_EVENTVWR, CK_W_PERFMON,  CK_W_TASKSCHD, CK_W_LUSRMGR,
    CK_W_GPEDIT,   CK_W_SECPOL,   CK_W_WF,       CK_W_WMIMGMT,
    CK_W_FSMGMT,   CK_W_CERTMGR,  CK_W_CERTLM,   CK_W_TPM,
    CK_W_PRINTMGR, CK_W_VIRTMGMT, CK_W_OPTFEAT,  CK_W_TASKMGR,
    CK_W_REGEDIT,  CK_W_NCPA,     CK_W_MMSYS,    CK_W_MMSYSREC,
    CK_W_SYSDM,    CK_W_APPWIZ,   CK_W_INETCPL,  CK_W_POWERCFG,
    CK_W_TIMEDATE, CK_W_NETPLWIZ,
    // Modern Settings URIs
    CK_W_SET_DISPLAY, CK_W_SET_BT, CK_W_SET_NET, CK_W_SET_UPDATE,
    CK_W_SET_APPS,    CK_W_SET_DEFENDER, CK_W_SET_SOUND, CK_W_SET_ABOUT,
    CK_W_SET_DISKS,
    // RSAT domain admin
    CK_W_DSA, CK_W_DSSITE, CK_W_DOMAIN, CK_W_ADSIEDIT,
    CK_W_GPMC, CK_W_DNSMGMT, CK_W_DHCPMGMT, CK_W_DFSMGMT, CK_W_RSOP,
    // Dev shells / tools
    CK_W_PWSH,    CK_W_PWSH_ADMIN,
    CK_W_VSCODE,  CK_W_CLAUDE,  CK_W_CODEX,
    CK_W_AWS,     CK_W_AZ,      CK_W_DOCTL,    CK_W_GH,
    CK_W_SCOOP,   CK_W_SYNAPSE,
    // Operator layer custom keycodes — multi-char operators
    CK_OP_FDIV,    // //
    CK_OP_WALRUS,  // :=
    CK_OP_AT,      // @  (decorator)
    CK_OP_ARROW,   // ->
    CK_OP_DCOL,    // ::
    CK_OP_INC,     // ++
    CK_OP_DEC,     // --
    CK_OP_POW,     // **
    CK_OP_AND,     // &&
    CK_OP_OR,      // ||
    CK_OP_NEQ,     // !=
    CK_OP_EQEQ,    // ==
    CK_OP_GE,      // >=
    CK_OP_LE,      // <=
    CK_OP_LSH,     // <<
    CK_OP_RSH,     // >>
    CK_OP_PLEQ,    // +=
    CK_OP_MNEQ,    // -=
    CK_OP_MULEQ,   // *=
    CK_OP_DIVEQ,   // /=
    CK_OP_MODEQ,   // %=
};

// ─── Keymaps (60 args each) ────────────────────────────────────
// LAYOUT order: row0L row0R row1L row1R row2L row2R
//               row3L k4F k9F row3R thumbL(5) thumbR(5)
//
// _BASE new layout:
//   Row 0: ;  B  W  F  G  Y
//   Row 1: ,  D  L  S  H  I
//   Row 2: '  A  E  T  N  O   (HOME ROW)
//   Row 3: .  P  M  C  R  U
//
// _GAME: tap dance removed — number row = plain digits,
//        surround keys = plain letters.
//        Single/double-tap F-key access removed for stability.

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[_BASE] = LAYOUT(
    KC_SCLN,KC_B,   KC_W,   KC_F,   KC_G,   KC_Y,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_COMM,KC_D,   KC_L,   KC_S,   KC_H,   KC_I,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_QUOT,KC_A,   KC_E,   KC_T,   KC_N,   KC_O,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_DOT, KC_P,   KC_M,   KC_C,   KC_R,   KC_U,
    CK_ENC, KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_LCTL,KC_LALT,KC_LSFT,LT(_NUM,KC_SPC),LT(_SYM,KC_BSPC),
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),

[_NUM] = LAYOUT(
    KC_ESC, KC_F1,  KC_F2,  KC_F3,  KC_F4,  KC_F5,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_TAB, KC_F6,  KC_F7,  KC_F8,  KC_F9,  KC_F10,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_F11, KC_1,   KC_2,   KC_3,   KC_4,   KC_5,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_F12, KC_6,   KC_7,   KC_8,   KC_9,   KC_0,
    KC_MUTE,KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_LCTL,KC_LALT,KC_LSFT,MO(_NAV),MO(_SYM),
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),

[_SYM] = LAYOUT(
    KC_LPRN,KC_LBRC,KC_LCBR,KC_LT,  KC_GT,  KC_RPRN,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_DQUO,KC_GRV, KC_BSLS,KC_SLSH,KC_PIPE,KC_QUES,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_EXLM,KC_AT,  KC_HASH,KC_DLR, KC_PERC,KC_CIRC,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_PLUS,KC_MINS,KC_ASTR,KC_EQL, KC_UNDS,KC_TILD,
    KC_MUTE,KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_LGUI,KC_LALT,KC_LCTL,MO(_NAV),KC_TRNS,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),

[_NAV] = LAYOUT(
    KC_ESC, KC_HOME,KC_UP,  KC_END, KC_PGUP,KC_INS,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_TAB, KC_LEFT,KC_DOWN,KC_RGHT,KC_PGDN,KC_DEL,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_BTN1,KC_MS_L,KC_MS_D,KC_MS_R,KC_BTN2,KC_BTN3,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_LGUI,KC_LALT,KC_LCTL,KC_LSFT,MO(_CFG),KC_CAPS,
    KC_MUTE,KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_TRNS,KC_TRNS,KC_TRNS,KC_TRNS,KC_TRNS,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),

[_CFG] = LAYOUT(
    QK_BOOT,EE_CLR, RGB_TOG,RGB_MOD,RGB_HUI,RGB_HUD,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_F1,  KC_F2,  KC_F3,  KC_F4,  RGB_VAI,RGB_VAD,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_F5,  KC_F6,  KC_F7,  KC_F8,  RGB_SAI,RGB_SAD,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_F9,  KC_F10, KC_F11, KC_F12, CK_GAMETOG,CK_CATTOG,
    KC_MUTE,KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_TRNS,KC_TRNS,KC_TRNS,KC_TRNS,KC_TRNS,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),

[_CAT] = LAYOUT(
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,CK_CATTOG,
    KC_MUTE,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO
),

// _GAME: plain keycodes, no tap dance
// Row 0: ESC 1  2  3  4  5   (number row — plain digits)
// Row 1: TAB Q  W  E  R  T
// Row 2: SFT A  S  D  F  G
// Row 3: CTL Z  X  C  V  Y
// Thumbs: GTOG ALT SPC ENT BSPC
// F-keys accessible via CFG layer or _NUM layer
[_GAME] = LAYOUT(
    KC_ESC, KC_1,   KC_2,   KC_3,   KC_4,   KC_5,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_TAB, KC_Q,   KC_W,   KC_E,   KC_R,   KC_T,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_LSFT,KC_A,   KC_S,   KC_D,   KC_F,   KC_G,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_LCTL,KC_Z,   KC_X,   KC_C,   KC_V,   KC_Y,
    KC_MUTE,KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    CK_GAMETOG,KC_LALT,KC_SPC,KC_ENT,KC_BSPC,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),

// _NUMPAD: full-takeover layer — calculator/data-entry style
// Triple-tap LSFT (T2 thumb) toggles on/off
// R1: NUM_LOCK  /  *  -  PRINT_SCREEN  PAUSE
// R2: 7  8  9  +  PG_UP  PG_DOWN
// R3: 4  5  6  NUMPAD_ENTER  HOME  END
// R4: 1  2  3  .  DEL  INS
// Thumbs: 0  LSFT  LCTL  NUMPAD_TOG  NUMPAD_TOG (exit)
[_NUMPAD] = LAYOUT(
    KC_NUM, KC_PSLS,KC_PAST,KC_PMNS,KC_PSCR,KC_PAUS,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_P7,  KC_P8,  KC_P9,  KC_PPLS,KC_PGUP,KC_PGDN,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_P4,  KC_P5,  KC_P6,  KC_PENT,KC_HOME,KC_END,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_P1,  KC_P2,  KC_P3,  KC_PDOT,KC_DEL, KC_INS,
    KC_MUTE,KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_P0,  KC_LSFT,KC_LCTL,LT(_NUM,KC_SPC),LT(_SYM,KC_BSPC),
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),

// _WIN: Windows admin & dev power-user layer
// Entry: Ctrl+Alt+Shift+W held 900ms (rare chord, never accidentally typed)
// Each key sends Win+R → command → Enter via SEND_STRING
// Row 0 (top):     Modern Settings URIs
// Row 1:           Classic Control Panel .cpl applets
// Row 2 (HOME):    Most-used MSC consoles (best ergonomics)
// Row 3 (bottom):  Security + RSAT domain admin
// Thumbs:          CTL ALT SFT EXIT EXIT
[_WIN] = LAYOUT(
    CK_W_SET_APPS,   CK_W_SET_UPDATE, CK_W_SET_NET,    CK_W_SET_BT,     CK_W_SET_DISPLAY,CK_W_SET_ABOUT,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    CK_W_NCPA,       CK_W_MMSYS,      CK_W_POWERCFG,   CK_W_TIMEDATE,   CK_W_INETCPL,    CK_W_APPWIZ,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    CK_W_COMPMGMT,   CK_W_SERVICES,   CK_W_TASKMGR,    CK_W_DEVMGMT,    CK_W_EVENTVWR,   CK_W_TASKSCHD,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    CK_W_GPEDIT,     CK_W_SECPOL,     CK_W_WF,         CK_W_DSA,        CK_W_GPMC,       CK_W_DNSMGMT,
    KC_MUTE,KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_LCTL,KC_LALT,KC_LSFT,CK_WINTOG,CK_WINTOG,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),

[_OPRS] = LAYOUT(
    KC_PLUS,KC_MINS,KC_ASTR,KC_SLSH,KC_PERC,CK_OP_POW,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    KC_EQL, CK_OP_EQEQ,CK_OP_NEQ,KC_LT,KC_GT,CK_OP_LE,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    CK_OP_AND,CK_OP_OR,KC_EXLM,KC_AMPR,KC_PIPE,KC_CIRC,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    CK_OP_LSH,CK_OP_RSH,KC_TILD,CK_OP_FDIV,CK_OP_WALRUS,CK_OP_AT,
    KC_MUTE,KC_NO,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,
    CK_OP_ARROW,CK_OP_DCOL,CK_OP_INC,CK_OP_DEC,KC_TRNS,
    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO
),
};

// ─── Encoder map ──────────────────────────────────────────────
#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]={ENCODER_CCW_CW(KC_VOLD,KC_VOLU)},
    [_NUM] ={ENCODER_CCW_CW(KC_PGUP,KC_PGDN)},
    [_SYM] ={ENCODER_CCW_CW(KC_LEFT,KC_RGHT)},
    [_NAV] ={ENCODER_CCW_CW(KC_WH_D,KC_WH_U)},
    [_CFG] ={ENCODER_CCW_CW(RGB_HUD,RGB_HUI)},
    [_CAT] ={ENCODER_CCW_CW(KC_VOLD,KC_VOLU)},
    [_GAME]={ENCODER_CCW_CW(KC_VOLD,KC_VOLU)},
    [_NUMPAD]={ENCODER_CCW_CW(KC_PGUP,KC_PGDN)},
    [_WIN]   ={ENCODER_CCW_CW(KC_VOLD,KC_VOLU)},
    [_OPRS]  ={ENCODER_CCW_CW(KC_VOLD,KC_VOLU)},
};
#endif

// ─── LED LUT ──────────────────────────────────────────────────
static const uint8_t PROGMEM led_lut[5][6] = {
    {28,21,20,11,10, 0},
    {27,22,19,12, 9, 1},
    {26,23,18,13, 8, 2},
    {25,24,17,14, 7, 3},
    {16,15, 6, 5, 4,255},
};
static uint8_t lut(uint8_t r, uint8_t c) {
    return pgm_read_byte(&led_lut[r][c]);
}

// ─── Combo pulse — flashes BOTH keys of the combo ─────────────
static uint8_t  pulse_led1  = 255;
static uint8_t  pulse_led2  = 255;
static uint32_t pulse_until = 0;
static void pulse2(uint8_t r1, uint8_t c1, uint8_t r2, uint8_t c2) {
    pulse_led1  = lut(r1, c1);
    pulse_led2  = lut(r2, c2);
    pulse_until = timer_read32() + 300;
}

// ─── Combos ───────────────────────────────────────────────────
enum combo_events {
    CB_TAB, CB_ESC, CB_ENT, CB_DEL, CB_CAPS, CB_BSPC,
    CB_K,   CB_J,   CB_Q,   CB_X,   CB_V,    CB_Z,
    CB_UNDO,CB_COPY,CB_PASTE,CB_CUT,CB_SALL,
    CB_PAREN,CB_BRACK,CB_BRACE,CB_ANGLE,
    CB_HOME,CB_END, CB_LEFT,CB_RIGHT,
    CB_AUTOC,
    // New combos
    CB_T4T5_ENT,    // T4+T5 → Enter
    CB_T3T4_DOT,    // T3+T4 → .
    CB_QUES,        // letter pair → ?
    CB_DQUO,        // letter pair → "
    CB_COLN,        // letter pair → :
    CB_SLSH,        // letter pair → /
    COMBO_LENGTH
};
uint16_t COMBO_LEN = COMBO_LENGTH;

// === Combo assignments — ranked by ergonomic accessibility ===
// TIER 1: Letters (highest priority — home row & home-adjacent)
//   V K on home row; X J Z Q on home-column verticals
// TIER 2: Utility (TAB ESC ENT DEL CAPS BSPC) — strong-finger pairs
// TIER 3: Navigation (HOME END LEFT RIGHT) — diagonals
// TIER 4: Brackets — column-vertical pairs
// TIER 5: Operators — remaining ergonomic pairs

// TIER 1 — LETTERS (most accessible)
static const uint16_t PROGMEM c_v[]    = {KC_A,    KC_E,    COMBO_END}; // home r2 c1+c2
static const uint16_t PROGMEM c_k[]    = {KC_E,    KC_N,    COMBO_END}; // home row r3 c2+c4 — frequency-optimized
static const uint16_t PROGMEM c_x[]    = {KC_S,    KC_H,    COMBO_END}; // row 2 c3+c4 adjacent
static const uint16_t PROGMEM c_j[]    = {KC_H,    KC_I,    COMBO_END}; // row 2 c4+c5 adjacent
static const uint16_t PROGMEM c_z[]    = {KC_DOT,  KC_P,    COMBO_END}; // row 4 c0+c1 adjacent
static const uint16_t PROGMEM c_q[]    = {KC_SCLN, KC_B,    COMBO_END}; // row 1 c0+c1 adjacent

// TIER 2 — UTILITY
static const uint16_t PROGMEM c_caps[] = {KC_QUOT, KC_A,    COMBO_END}; // home pinky r2 c0+c1
static const uint16_t PROGMEM c_ent[]  = {KC_E,    KC_T,    COMBO_END}; // home r2 c2+c3
static const uint16_t PROGMEM c_tab[]  = {KC_D,    KC_L,    COMBO_END}; // row 1 c1+c2
static const uint16_t PROGMEM c_bspc[] = {KC_L,    KC_S,    COMBO_END}; // row 1 c2+c3
static const uint16_t PROGMEM c_del[]  = {KC_M,    KC_C,    COMBO_END}; // row 3 c2+c3
static const uint16_t PROGMEM c_esc[]  = {KC_SCLN, KC_COMM, COMBO_END}; // col 0 r0+r1 pinky


// TIER 3 — EDITING (row 3 cluster — easy non-word pairs)
static const uint16_t PROGMEM c_undo[] = {KC_P,    KC_M,    COMBO_END}; // r3 c1+c2
static const uint16_t PROGMEM c_copy[] = {KC_C,    KC_R,    COMBO_END}; // r3 c3+c4
static const uint16_t PROGMEM c_paste[]= {KC_R,    KC_U,    COMBO_END}; // r3 c4+c5
static const uint16_t PROGMEM c_cut[]  = {KC_M,    KC_R,    COMBO_END}; // r3 c2+c4
static const uint16_t PROGMEM c_sall[] = {KC_DOT,  KC_M,    COMBO_END}; // r3 c0+c2
// TIER 3 — NAVIGATION
static const uint16_t PROGMEM c_home[] = {KC_B,    KC_L,    COMBO_END}; // r0c1+r1c2 diag
static const uint16_t PROGMEM c_end[]  = {KC_G,    KC_I,    COMBO_END}; // r0c4+r1c5 diag
static const uint16_t PROGMEM c_left[] = {KC_T,    KC_N,    COMBO_END}; // home r2 c3+c4
static const uint16_t PROGMEM c_rght[] = {KC_E,    KC_O,    COMBO_END}; // home r2 c2+c5
static const uint16_t PROGMEM c_autoc[]= {KC_QUOT, KC_O,    COMBO_END}; // home r2 c0+c5 — Ctrl+Space autocomplete

// NEW thumb chords
static const uint16_t PROGMEM c_t4t5_ent[] = {LT(_NUM,KC_SPC), LT(_SYM,KC_BSPC), COMBO_END};
static const uint16_t PROGMEM c_t3t4_dot[] = {KC_LSFT, LT(_NUM,KC_SPC), COMBO_END};

// NEW letter pair combos (chars not on BASE)
static const uint16_t PROGMEM c_ques[] = {KC_W, KC_F,    COMBO_END}; // r0 c2+c3 — ?
static const uint16_t PROGMEM c_dquo[] = {KC_B, KC_W,    COMBO_END}; // r0 c1+c2 — "
static const uint16_t PROGMEM c_coln[] = {KC_F, KC_G,    COMBO_END}; // r0 c3+c4 — :
static const uint16_t PROGMEM c_slsh[] = {KC_G, KC_Y,    COMBO_END}; // r0 c4+c5 — /

// TIER 4 — BRACKETS (column-vertical pairs)
static const uint16_t PROGMEM c_paren[]= {KC_B,    KC_D,    COMBO_END}; // col 1 r0+r1
static const uint16_t PROGMEM c_brack[]= {KC_W,    KC_L,    COMBO_END}; // col 2 r0+r1
static const uint16_t PROGMEM c_brace[]= {KC_F,    KC_S,    COMBO_END}; // col 3 r0+r1
static const uint16_t PROGMEM c_angle[]= {KC_G,    KC_H,    COMBO_END}; // col 4 r0+r1

combo_t key_combos[] = {
    [CB_TAB]  = COMBO(c_tab, KC_NO),
    [CB_ESC]  = COMBO(c_esc, KC_NO),
    [CB_ENT]  = COMBO(c_ent, KC_NO),
    [CB_DEL]  = COMBO(c_del, KC_NO),
    [CB_CAPS] = COMBO(c_caps, KC_NO),
    [CB_BSPC] = COMBO(c_bspc, KC_NO),
    [CB_K]    = COMBO(c_k, KC_NO),
    [CB_J]    = COMBO(c_j, KC_NO),
    [CB_Q]    = COMBO(c_q, KC_NO),
    [CB_X]    = COMBO(c_x, KC_NO),
    [CB_V]    = COMBO(c_v, KC_NO),
    [CB_Z]    = COMBO(c_z, KC_NO),
    [CB_UNDO] = COMBO(c_undo, KC_NO),
    [CB_COPY] = COMBO(c_copy, KC_NO),
    [CB_PASTE]= COMBO(c_paste, KC_NO),
    [CB_CUT]  = COMBO(c_cut, KC_NO),
    [CB_SALL] = COMBO(c_sall, KC_NO),
    [CB_PAREN]= COMBO(c_paren, KC_NO),
    [CB_BRACK]= COMBO(c_brack, KC_NO),
    [CB_BRACE]= COMBO(c_brace, KC_NO),
    [CB_ANGLE]= COMBO(c_angle, KC_NO),
    [CB_HOME] = COMBO(c_home, KC_NO),
    [CB_END]  = COMBO(c_end,  KC_NO),
    [CB_LEFT] = COMBO(c_left, KC_NO),
    [CB_RIGHT]= COMBO(c_rght, KC_NO),
    [CB_AUTOC]= COMBO(c_autoc, KC_NO),
    [CB_T4T5_ENT] = COMBO(c_t4t5_ent, KC_NO),
    [CB_T3T4_DOT] = COMBO(c_t3t4_dot, KC_NO),
    [CB_QUES]     = COMBO(c_ques, KC_NO),
    [CB_DQUO]     = COMBO(c_dquo, KC_NO),
    [CB_COLN]     = COMBO(c_coln, KC_NO),
    [CB_SLSH]     = COMBO(c_slsh, KC_NO),
};

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (!pressed) return;
    switch (combo_index) {
        case CB_TAB:   tap_code(KC_TAB);               pulse2(1,1,1,2); break;
        case CB_ESC:   tap_code(KC_ESC);               pulse2(0,0,1,0); break;
        case CB_ENT:   tap_code(KC_ENT);               pulse2(2,2,2,3); break;
        case CB_DEL:   tap_code(KC_DEL);               pulse2(3,2,3,3); break;
        case CB_CAPS:  tap_code(KC_CAPS);              pulse2(2,0,2,1); break;
        case CB_BSPC:  tap_code(KC_BSPC);              pulse2(1,2,1,3); break;
        case CB_K:     tap_code(KC_K);                 pulse2(2,2,2,4); break;
        case CB_J:     tap_code(KC_J);                 pulse2(1,4,1,5); break;
        case CB_Q:     tap_code(KC_Q);                 pulse2(0,0,0,1); break;
        case CB_X:     tap_code(KC_X);                 pulse2(1,3,1,4); break;
        case CB_V:     tap_code(KC_V);                 pulse2(2,1,2,2); break;
        case CB_Z:     tap_code(KC_Z);                 pulse2(3,0,3,1); break;
        case CB_UNDO:  tap_code16(LCTL(KC_Z));         pulse2(3,1,3,2); break;
        case CB_COPY:  tap_code16(LCTL(KC_C));         pulse2(3,3,3,4); break;
        case CB_PASTE: tap_code16(LCTL(KC_V));         pulse2(3,4,3,5); break;
        case CB_CUT:   tap_code16(LCTL(KC_X));         pulse2(3,2,3,4); break;
        case CB_SALL:  tap_code16(LCTL(KC_A));         pulse2(3,0,3,2); break;
        case CB_PAREN: SEND_STRING("()"SS_TAP(X_LEFT));pulse2(0,1,1,1); break;
        case CB_BRACK: SEND_STRING("[]"SS_TAP(X_LEFT));pulse2(0,2,1,2); break;
        case CB_BRACE: SEND_STRING("{}"SS_TAP(X_LEFT));pulse2(0,3,1,3); break;
        case CB_ANGLE: SEND_STRING("<>"SS_TAP(X_LEFT));pulse2(0,4,1,4); break;
        case CB_HOME:  tap_code(KC_HOME);              pulse2(0,1,1,2); break;
        case CB_END:   tap_code(KC_END);               pulse2(0,4,1,5); break;
        case CB_LEFT:  tap_code(KC_LEFT);              pulse2(2,3,2,4); break;
        case CB_RIGHT: tap_code(KC_RGHT);              pulse2(2,2,2,5); break;
        case CB_AUTOC: tap_code16(LCTL(KC_SPC));         pulse2(2,0,2,5); break;
        // New thumb chords — pulse2 takes (row,col) — thumbs are virtual,
        // use thumb LED positions: T3=lut(4,2), T4=lut(4,3), T5=lut(4,4)
        case CB_T4T5_ENT: tap_code(KC_ENT);  pulse2(4,3,4,4); break;
        case CB_T3T4_DOT: tap_code(KC_DOT);  pulse2(4,2,4,3); break;
        // New letter-pair combos for missing punctuation
        case CB_QUES:  tap_code16(KC_QUES);  pulse2(0,2,0,3); break;
        case CB_DQUO:  tap_code16(KC_DQUO);  pulse2(0,1,0,2); break;
        case CB_COLN:  tap_code16(KC_COLN);  pulse2(0,3,0,4); break;
        case CB_SLSH:  tap_code(KC_SLSH);    pulse2(0,4,0,5); break;
    }
}

// ─── SOCD ─────────────────────────────────────────────────────
typedef struct { uint16_t a,b; bool ad,bd; } socd_t;
static socd_t socd[3] = {
    {KC_W,KC_S,false,false},
    {KC_A,KC_D,false,false},
    {KC_Q,KC_E,false,false},
};
static bool socd_handle(uint16_t kc, bool pr) {
    for (uint8_t i=0; i<3; i++) {
        socd_t *p = &socd[i];
        if (kc==p->a) {
            if (pr) { if(p->bd) unregister_code(p->b); register_code(p->a); p->ad=true; }
            else    { unregister_code(p->a); p->ad=false; if(p->bd) register_code(p->b); }
            return false;
        }
        if (kc==p->b) {
            if (pr) { if(p->ad) unregister_code(p->a); register_code(p->b); p->bd=true; }
            else    { unregister_code(p->b); p->bd=false; if(p->ad) register_code(p->a); }
            return false;
        }
    }
    return true;
}

// ─── Chord detection ──────────────────────────────────────────
// CAT  chord: T0+T1+T2 (LCTL+LALT+LSFT) alone 500ms → _CAT on
// GAME chord: DOT + Y held simultaneously 500ms → _GAME on
static bool t0=false,t1=false,t2=false,t3=false,t4=false;
static bool dot_dn=false, y_dn=false;
static uint32_t cat_t=0, game_t=0;
static bool cat_arm=false, game_arm=false, numpad_arm=false;
static uint32_t numpad_t=0;

static void thumb_track(uint16_t kc, bool pr) {
    // Track thumb keys for cat chord
    switch(kc) {
        case KC_LCTL:           t0=pr; break;
        case KC_LALT:           t1=pr; break;
        case KC_LSFT:           t2=pr; break;
        case LT(_NUM,KC_SPC):   t3=pr; break;
        case LT(_SYM,KC_BSPC):  t4=pr; break;
        default: break;
    }
    // Track DOT and Y for game chord
    if (kc == KC_DOT) dot_dn = pr;
    if (kc == KC_Y)   y_dn   = pr;

    // CAT: T0+T1+T2, no other thumbs
    bool ctrio = t0&&t1&&t2&&!t3&&!t4;
    if (ctrio  && !cat_arm)  { cat_arm=true;  cat_t=timer_read32(); }
    else if (!ctrio)          cat_arm=false;

    // GAME: DOT+Y both held
    bool gpair = dot_dn && y_dn;
    if (gpair  && !game_arm) { game_arm=true; game_t=timer_read32(); }
    else if (!gpair)          game_arm=false;

    // NUMPAD: T4+T5 both held simultaneously
    bool nppair = t3 && t4;
    if (nppair && !numpad_arm) { numpad_arm = true; numpad_t = timer_read32(); }
    else if (!nppair)           numpad_arm = false;
}

static void chord_tick(void) {
    if (cat_arm  && timer_elapsed32(cat_t)  >= 500) {
        cat_arm=false; clear_mods(); layer_on(_CAT);
    }
    if (game_arm && timer_elapsed32(game_t) >= 500) {
        game_arm=false; layer_on(_GAME);
    }
    // NUMPAD chord: T4+T5 simultaneously held 500ms
    if (numpad_arm && timer_elapsed32(numpad_t) >= 500) {
        numpad_arm = false;
        clear_keyboard();
        unregister_mods(MOD_MASK_CSAG);
        wait_ms(20);
        layer_invert(_NUMPAD);
    }
}

// ─── Quad-tap LALT → toggle _WIN ──────────────────────────────
// Count 4 distinct LALT presses within a 900ms window → toggle layer.
// Same approach used by LSFT triple-tap for _NUMPAD.
static uint8_t  alt_taps   = 0;
static uint32_t alt_window = 0;
#define ALT_QUAD_WINDOW 900

static void alt_quad_track(bool pressed) {
    if (!pressed) return;
    uint32_t now = timer_read32();
    if (alt_taps == 0 || (now - alt_window) > ALT_QUAD_WINDOW) {
        alt_taps = 1;
        alt_window = now;
    } else {
        alt_taps++;
        if (alt_taps >= 4) {
            alt_taps = 0;
            // Safety: clear keyboard state before layer flip
            clear_keyboard();
            unregister_mods(MOD_MASK_CSAG);
            wait_ms(20);
            layer_invert(_WIN);
        }
    }
}

// Quad-tap LCTL (T1) → toggle _GAME — 900ms window
static uint8_t  ctl_taps   = 0;
static uint32_t ctl_window = 0;
#define CTL_QUAD_WINDOW 900

static void ctl_quad_track(bool pressed) {
    if (!pressed) return;
    uint32_t now = timer_read32();
    if (ctl_taps == 0 || (now - ctl_window) > CTL_QUAD_WINDOW) {
        ctl_taps = 1;
        ctl_window = now;
    } else {
        ctl_taps++;
        if (ctl_taps >= 4) {
            ctl_taps = 0;
            clear_keyboard();
            unregister_mods(MOD_MASK_CSAG);
            wait_ms(20);
            layer_invert(_GAME);
        }
    }
}

// Quad-tap T5 (LT(_SYM, KC_BSPC)) → toggle _NUMPAD — 900ms window
// Only counts press events; holding T5 still activates _SYM normally.
static uint8_t  t5_taps   = 0;
static uint32_t t5_window = 0;
#define T5_QUAD_WINDOW 900

static void t5_quad_track(bool pressed) {
    if (!pressed) return;
    uint32_t now = timer_read32();
    if (t5_taps == 0 || (now - t5_window) > T5_QUAD_WINDOW) {
        t5_taps = 1;
        t5_window = now;
    } else {
        t5_taps++;
        if (t5_taps >= 4) {
            t5_taps = 0;
            clear_keyboard();
            unregister_code(KC_BSPC);
            unregister_mods(MOD_MASK_CSAG);
            wait_ms(20);
            layer_invert(_NUMPAD);
        }
    }
}

// Quad-tap T4 (LT(_NUM, KC_SPC)) → toggle _OPRS — 900ms window
// Only counts press events; holding T4 still activates _NUM normally.
static uint8_t  t4_taps   = 0;
static uint32_t t4_window = 0;
#define T4_QUAD_WINDOW 900

static void t4_quad_track(bool pressed) {
    if (!pressed) return;
    uint32_t now = timer_read32();
    if (t4_taps == 0 || (now - t4_window) > T4_QUAD_WINDOW) {
        t4_taps = 1;
        t4_window = now;
    } else {
        t4_taps++;
        if (t4_taps >= 4) {
            t4_taps = 0;
            clear_keyboard();
            unregister_code(KC_SPC);
            unregister_mods(MOD_MASK_CSAG);
            wait_ms(20);
            layer_invert(_OPRS);
        }
    }
}


static void win_run_command(const char *cmd) {
    // Open Run dialog
    register_code(KC_LGUI);
    tap_code(KC_R);
    unregister_code(KC_LGUI);
    wait_ms(150);  // allow Run dialog to open
    // Type the command
    send_string(cmd);
    wait_ms(50);
    // Execute
    tap_code(KC_ENTER);
}

// Count distinct LSFT key-down events within a 500ms window
// 3 taps within window → toggle _NUMPAD layer

// ─── Encoder long-press ───────────────────────────────────────
static uint32_t enc_t = 0;

// ─── process_record_user ──────────────────────────────────────
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (get_highest_layer(layer_state) == _GAME) {
        switch (keycode) {
            case KC_W: case KC_S: case KC_A:
            case KC_D: case KC_Q: case KC_E:
                return socd_handle(keycode, record->event.pressed);
        }
    }
    thumb_track(keycode, record->event.pressed);
    // Quad-tap detectors for special-layer toggles (900ms windows):
    //   LALT → _WIN    (T2)
    //   LCTL → _GAME   (T1)
    //   T5   → _NUMPAD (LT(_SYM, KC_BSPC) — counted only on press events)
    if (keycode == KC_LALT) {
        alt_quad_track(record->event.pressed);
    }
    if (keycode == KC_LCTL) {
        ctl_quad_track(record->event.pressed);
    }
    if (keycode == LT(_SYM, KC_BSPC)) {
        t5_quad_track(record->event.pressed);
    }
    if (keycode == LT(_NUM, KC_SPC)) {
        t4_quad_track(record->event.pressed);
    }
    switch (keycode) {
        case CK_ENC:
            if (record->event.pressed) {
                enc_t = timer_read32();
            } else {
                if (timer_elapsed32(enc_t) >= 500) {
                    if (layer_state_is(_CAT))    layer_off(_CAT);
                    if (layer_state_is(_GAME))   layer_off(_GAME);
                    if (layer_state_is(_NUMPAD)) layer_off(_NUMPAD);
                    if (layer_state_is(_WIN))    layer_off(_WIN);
                    if (!layer_state_is(_CAT) && !layer_state_is(_GAME) && !layer_state_is(_NUMPAD) && !layer_state_is(_WIN))
                        tap_code(KC_MUTE);
                } else {
                    tap_code(KC_MUTE);
                }
            }
            return false;
        case CK_GAMETOG:
            if (record->event.pressed) layer_invert(_GAME);
            return false;
        case CK_CATTOG:
            if (record->event.pressed) layer_invert(_CAT);
            return false;
        case CK_NUMPADTOG:
            if (record->event.pressed) {
                layer_off(_NUMPAD);
                clear_mods();
            }
            return false;

        // ═══ Windows layer toggle ═══
        case CK_WINTOG:
            if (record->event.pressed) {
                layer_off(_WIN);
                clear_mods();
            }
            return false;

        // ═══ Operator layer multi-char keycodes ═══
        case CK_OP_FDIV:   if (record->event.pressed) SEND_STRING("//");  return false;
        case CK_OP_WALRUS: if (record->event.pressed) SEND_STRING(":=");  return false;
        case CK_OP_AT:     if (record->event.pressed) SEND_STRING("@");   return false;
        case CK_OP_ARROW:  if (record->event.pressed) SEND_STRING("->");  return false;
        case CK_OP_DCOL:   if (record->event.pressed) SEND_STRING("::");  return false;
        case CK_OP_INC:    if (record->event.pressed) SEND_STRING("++");  return false;
        case CK_OP_DEC:    if (record->event.pressed) SEND_STRING("--");  return false;
        case CK_OP_POW:    if (record->event.pressed) SEND_STRING("**");  return false;
        case CK_OP_AND:    if (record->event.pressed) SEND_STRING("&&");  return false;
        case CK_OP_OR:     if (record->event.pressed) SEND_STRING("||");  return false;
        case CK_OP_NEQ:    if (record->event.pressed) SEND_STRING("!=");  return false;
        case CK_OP_EQEQ:   if (record->event.pressed) SEND_STRING("==");  return false;
        case CK_OP_GE:     if (record->event.pressed) SEND_STRING(">=");  return false;
        case CK_OP_LE:     if (record->event.pressed) SEND_STRING("<=");  return false;
        case CK_OP_LSH:    if (record->event.pressed) SEND_STRING("<<");  return false;
        case CK_OP_RSH:    if (record->event.pressed) SEND_STRING(">>");  return false;
        case CK_OP_PLEQ:   if (record->event.pressed) SEND_STRING("+=");  return false;
        case CK_OP_MNEQ:   if (record->event.pressed) SEND_STRING("-=");  return false;
        case CK_OP_MULEQ:  if (record->event.pressed) SEND_STRING("*=");  return false;
        case CK_OP_DIVEQ:  if (record->event.pressed) SEND_STRING("/=");  return false;
        case CK_OP_MODEQ:  if (record->event.pressed) SEND_STRING("%=");  return false;

        // ═══ MSC snap-ins (stock Windows 11) ═══
        case CK_W_COMPMGMT:  if (record->event.pressed) win_run_command("compmgmt.msc");  return false;
        case CK_W_SERVICES:  if (record->event.pressed) win_run_command("services.msc");  return false;
        case CK_W_DEVMGMT:   if (record->event.pressed) win_run_command("devmgmt.msc");   return false;
        case CK_W_DISKMGMT:  if (record->event.pressed) win_run_command("diskmgmt.msc");  return false;
        case CK_W_EVENTVWR:  if (record->event.pressed) win_run_command("eventvwr.msc");  return false;
        case CK_W_PERFMON:   if (record->event.pressed) win_run_command("perfmon.msc");   return false;
        case CK_W_TASKSCHD:  if (record->event.pressed) win_run_command("taskschd.msc");  return false;
        case CK_W_LUSRMGR:   if (record->event.pressed) win_run_command("lusrmgr.msc");   return false;
        case CK_W_GPEDIT:    if (record->event.pressed) win_run_command("gpedit.msc");    return false;
        case CK_W_SECPOL:    if (record->event.pressed) win_run_command("secpol.msc");    return false;
        case CK_W_WF:        if (record->event.pressed) win_run_command("wf.msc");        return false;
        case CK_W_WMIMGMT:   if (record->event.pressed) win_run_command("wmimgmt.msc");   return false;
        case CK_W_FSMGMT:    if (record->event.pressed) win_run_command("fsmgmt.msc");    return false;
        case CK_W_CERTMGR:   if (record->event.pressed) win_run_command("certmgr.msc");   return false;
        case CK_W_CERTLM:    if (record->event.pressed) win_run_command("certlm.msc");    return false;
        case CK_W_TPM:       if (record->event.pressed) win_run_command("tpm.msc");       return false;
        case CK_W_PRINTMGR:  if (record->event.pressed) win_run_command("printmanagement.msc"); return false;
        case CK_W_VIRTMGMT:  if (record->event.pressed) win_run_command("virtmgmt.msc");  return false;

        // ═══ Control Panel applets ═══
        case CK_W_APPWIZ:    if (record->event.pressed) win_run_command("appwiz.cpl");    return false;
        case CK_W_NCPA:      if (record->event.pressed) win_run_command("ncpa.cpl");      return false;
        case CK_W_MMSYS:     if (record->event.pressed) win_run_command("mmsys.cpl");     return false;
        case CK_W_MMSYSREC:  if (record->event.pressed) win_run_command("mmsys.cpl ,1");  return false;
        case CK_W_SYSDM:     if (record->event.pressed) win_run_command("sysdm.cpl");     return false;
        case CK_W_INETCPL:   if (record->event.pressed) win_run_command("inetcpl.cpl");   return false;
        case CK_W_POWERCFG:  if (record->event.pressed) win_run_command("powercfg.cpl");  return false;
        case CK_W_TIMEDATE:  if (record->event.pressed) win_run_command("timedate.cpl");  return false;
        case CK_W_NETPLWIZ:  if (record->event.pressed) win_run_command("netplwiz");      return false;

        // ═══ System utilities ═══
        case CK_W_OPTFEAT:   if (record->event.pressed) win_run_command("optionalfeatures"); return false;
        case CK_W_TASKMGR:   if (record->event.pressed) win_run_command("taskmgr");      return false;
        case CK_W_REGEDIT:   if (record->event.pressed) win_run_command("regedit");      return false;

        // ═══ Modern Settings URIs ═══
        case CK_W_SET_DISPLAY:  if (record->event.pressed) win_run_command("ms-settings:display");        return false;
        case CK_W_SET_BT:       if (record->event.pressed) win_run_command("ms-settings:bluetooth");      return false;
        case CK_W_SET_NET:      if (record->event.pressed) win_run_command("ms-settings:network-status"); return false;
        case CK_W_SET_UPDATE:   if (record->event.pressed) win_run_command("ms-settings:windowsupdate");  return false;
        case CK_W_SET_APPS:     if (record->event.pressed) win_run_command("ms-settings:appsfeatures");   return false;
        case CK_W_SET_DEFENDER: if (record->event.pressed) win_run_command("windowsdefender:");           return false;
        case CK_W_SET_SOUND:    if (record->event.pressed) win_run_command("ms-settings:sound");          return false;
        case CK_W_SET_ABOUT:    if (record->event.pressed) win_run_command("ms-settings:about");          return false;
        case CK_W_SET_DISKS:    if (record->event.pressed) win_run_command("ms-settings:disksandvolumes");return false;

        // ═══ RSAT domain admin (requires RSAT installed) ═══
        case CK_W_DSA:       if (record->event.pressed) win_run_command("dsa.msc");      return false;
        case CK_W_DSSITE:    if (record->event.pressed) win_run_command("dssite.msc");   return false;
        case CK_W_DOMAIN:    if (record->event.pressed) win_run_command("domain.msc");   return false;
        case CK_W_ADSIEDIT:  if (record->event.pressed) win_run_command("adsiedit.msc"); return false;
        case CK_W_GPMC:      if (record->event.pressed) win_run_command("gpmc.msc");     return false;
        case CK_W_DNSMGMT:   if (record->event.pressed) win_run_command("dnsmgmt.msc");  return false;
        case CK_W_DHCPMGMT:  if (record->event.pressed) win_run_command("dhcpmgmt.msc"); return false;
        case CK_W_DFSMGMT:   if (record->event.pressed) win_run_command("dfsmgmt.msc");  return false;
        case CK_W_RSOP:      if (record->event.pressed) win_run_command("rsop.msc");     return false;

        // ═══ Dev shells & CLI tools (all target pwsh 7) ═══
        case CK_W_PWSH:      if (record->event.pressed) win_run_command("pwsh");                                                return false;
        case CK_W_PWSH_ADMIN:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                send_string("pwsh");
                wait_ms(50);
                // Ctrl+Shift+Enter to elevate
                register_code(KC_LCTL);
                register_code(KC_LSFT);
                tap_code(KC_ENTER);
                unregister_code(KC_LSFT);
                unregister_code(KC_LCTL);
            }
            return false;
        case CK_W_VSCODE:    if (record->event.pressed) win_run_command("code");                                                return false;
        case CK_W_CLAUDE:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                send_string("pwsh -NoExit -Command \"claude\"");
                wait_ms(50);
                tap_code(KC_ENTER);
            }
            return false;
        case CK_W_CODEX:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                send_string("pwsh -NoExit -Command \"codex\"");
                wait_ms(50);
                tap_code(KC_ENTER);
            }
            return false;
        case CK_W_AWS:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                send_string("pwsh -NoExit -Command \"aws sts get-caller-identity\"");
                wait_ms(50);
                tap_code(KC_ENTER);
            }
            return false;
        case CK_W_AZ:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                send_string("pwsh -NoExit -Command \"az account show\"");
                wait_ms(50);
                tap_code(KC_ENTER);
            }
            return false;
        case CK_W_DOCTL:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                send_string("pwsh -NoExit -Command \"doctl account get\"");
                wait_ms(50);
                tap_code(KC_ENTER);
            }
            return false;
        case CK_W_GH:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                send_string("pwsh -NoExit -Command \"gh auth status\"");
                wait_ms(50);
                tap_code(KC_ENTER);
            }
            return false;
        case CK_W_SCOOP:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                send_string("pwsh -NoExit -Command \"scoop status\"");
                wait_ms(50);
                tap_code(KC_ENTER);
            }
            return false;
        case CK_W_SYNAPSE:
            // Synapse 4 has no Win+R short name — type full path
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_R);
                unregister_code(KC_LGUI);
                wait_ms(150);
                // Use SS_TAP for the quotes since shifted ' is "
                send_string("\"C:\\Program Files\\Razer\\RazerAppEngine\\RazerAppEngine.exe\" --url-params=apps=synapse");
                wait_ms(50);
                tap_code(KC_ENTER);
            }
            return false;
    }
    return true;
}

// ─── housekeeping ─────────────────────────────────────────────
void housekeeping_task_user(void) { chord_tick(); }

// ─── RGB ──────────────────────────────────────────────────────
layer_state_t layer_state_set_user(layer_state_t state) {
    switch (get_highest_layer(state)) {
        case _BASE:
            // Green gradient (swapped from NAV)
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(85, 255, 200);
            rgb_matrix_set_speed_noeeprom(30);
            break;
        case _NUM:
            // Dramatic blue fading to white — cycle left/right gives sweep effect
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(170, 220, 230);
            rgb_matrix_set_speed_noeeprom(25);
            break;
        case _SYM:
            // Ice blue — cool cyan-white gradient, gentle speed
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(148, 120, 200);
            rgb_matrix_set_speed_noeeprom(15);
            break;
        case _NAV:
            // Dramatic red — deep saturated crimson gradient (swapped from BASE)
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(0, 255, 220);
            rgb_matrix_set_speed_noeeprom(20);
            break;
        case _CFG:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(170, 255, 200);
            rgb_matrix_set_speed_noeeprom(30);
            break;
        case _CAT:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(213, 255, 200);
            rgb_matrix_set_speed_noeeprom(30);
            break;
        case _GAME:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(191, 255, 140);
            rgb_matrix_set_speed_noeeprom(30);
            break;
        case _NUMPAD:
            // Bright green-blue gradient — calculator/data-entry mode
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(110, 255, 240);
            rgb_matrix_set_speed_noeeprom(35);
            break;
        case _WIN:
            // Windows-blue gradient — admin power-user mode
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(153, 255, 220);
            rgb_matrix_set_speed_noeeprom(25);
            break;
        case _OPRS:
            // Yellow → green gradient (north-to-south) for operator layer
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(60, 255, 230);  // midpoint hue (between 43=yellow, 85=green)
            rgb_matrix_set_speed_noeeprom(20);
            break;
        default:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(0, 255, 200);
            rgb_matrix_set_speed_noeeprom(30);
            break;
    }
    return state;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);

    if (layer == _CAT) {
        RGB v = hsv_to_rgb((HSV){213,255,200});
        for (uint8_t i=led_min; i<led_max; i++) {
            if (i<29) rgb_matrix_set_color(i, v.r, v.g, v.b);
            else      rgb_matrix_set_color(i, 0, 0, 0);
        }
    }

    if (layer == _GAME) {
        RGB wasd = hsv_to_rgb((HSV){30, 255,180});
        RGB sur  = hsv_to_rgb((HSV){15, 255,160});
        RGB num  = hsv_to_rgb((HSV){140,30, 200});
        RGB t5c  = hsv_to_rgb((HSV){38, 30, 200});
        // WASD: W=r1c2, A=r2c1, S=r2c2, D=r2c3
        rgb_matrix_set_color(lut(1,2),wasd.r,wasd.g,wasd.b);
        rgb_matrix_set_color(lut(2,1),wasd.r,wasd.g,wasd.b);
        rgb_matrix_set_color(lut(2,2),wasd.r,wasd.g,wasd.b);
        rgb_matrix_set_color(lut(2,3),wasd.r,wasd.g,wasd.b);
        // Surrounds
        const uint8_t sg[][2]={{1,1},{1,3},{1,4},{2,4},{2,5},
                               {3,1},{3,2},{3,3},{3,4},{1,5},{3,5}};
        for (uint8_t i=0;i<11;i++)
            rgb_matrix_set_color(lut(sg[i][0],sg[i][1]),sur.r,sur.g,sur.b);
        // Number row
        for (uint8_t c=0;c<6;c++)
            rgb_matrix_set_color(lut(0,c),num.r,num.g,num.b);
        // Thumb T5
        rgb_matrix_set_color(lut(4,4),t5c.r,t5c.g,t5c.b);
    }

    // Combo pulse — magenta on BOTH combo keys, always last
    if (timer_read32() < pulse_until) {
        if (pulse_led1 != 255) rgb_matrix_set_color(pulse_led1, 255, 0, 255);
        if (pulse_led2 != 255) rgb_matrix_set_color(pulse_led2, 255, 0, 255);
    } else {
        pulse_led1 = 255;
        pulse_led2 = 255;
    }

    return false;
}

// ─── OLED ─────────────────────────────────────────────────────
#ifdef OLED_ENABLE
oled_rotation_t oled_init_user(oled_rotation_t r) { return OLED_ROTATION_270; }

static const char PROGMEM bmp_base[72]={
    0x00,0x00,0xFE,0x82,0x82,0x82,0xFE,0x00,0xFE,0x12,0x12,0x12,
    0xEC,0x00,0xFE,0x82,0x82,0x7C,0x00,0xFE,0x10,0x28,0x44,0x00,
    0x00,0x00,0xFF,0x81,0x81,0x81,0xFF,0x00,0xFF,0x00,0x00,0x00,
    0xFF,0x00,0xFF,0x81,0x81,0x7E,0x00,0xFF,0x00,0x00,0x00,0x00,
    0x00,0x00,0x3F,0x20,0x20,0x20,0x3F,0x00,0x3F,0x20,0x20,0x20,
    0x3F,0x00,0x3F,0x20,0x20,0x1F,0x00,0x3F,0x00,0x00,0x00,0x00,
};
static const char PROGMEM bmp_num[72]={
    0x00,0x08,0xF8,0x00,0xF0,0x08,0x08,0xF0,0x00,0xF0,0x88,0x88,
    0x70,0x00,0x18,0x08,0x08,0xF8,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0xFF,0x00,0x0F,0x08,0x08,0x0F,0x00,0x0F,0x08,0x08,
    0x0F,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x3F,0x00,0x38,0x20,0x20,0x3F,0x00,0x38,0x20,0x20,
    0x38,0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00,0x00,0x00,
};
static const char PROGMEM bmp_sym[72]={
    0x00,0x00,0xC0,0xE0,0x30,0x18,0x0C,0x06,0x06,0x0C,0x18,0x30,
    0xE0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x03,0x07,0x0C,0x18,0x30,0x60,0x60,0x30,0x18,0x0C,
    0x07,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
static const char PROGMEM bmp_nav[72]={
    0x00,0x00,0x80,0xC0,0xE0,0xF0,0xF8,0xFC,0xF8,0xF0,0xE0,0xC0,
    0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x01,0x03,0xFF,0x03,0x01,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x03,0x01,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
static const char PROGMEM bmp_cfg[72]={
    0x00,0x60,0x70,0x38,0x1C,0x0E,0x0E,0x1C,0x38,0x70,0x60,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x06,0x0E,0x1C,0x38,0x70,0x70,0x38,0x1C,0x0E,0x06,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
static const char PROGMEM bmp_cat[72]={
    0x00,0xC0,0xE0,0x70,0x38,0x38,0x18,0x18,0x18,0x18,0x18,0x18,
    0x38,0x38,0x70,0xE0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0xFF,0xFF,0x00,0x00,0xC3,0xE7,0xE7,0xC3,0x00,0x00,0x18,
    0x00,0x00,0x00,0xFF,0xFF,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x03,0x07,0x0E,0x1C,0x18,0x18,0x18,0x18,0x18,0x18,0x18,
    0x1C,0x0E,0x07,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
static const char PROGMEM bmp_numpad[72]={
    // Page 0 (top 8 rows): outer border top + top row of buttons
    0xFF,0x81,0x81,0xFF,0x81,0x81,0xFF,0x81,
    0x81,0xFF,0x81,0x81,0xFF,0x81,0x81,0xFF,
    0x81,0x81,0xFF,0x81,0x81,0xFF,0xFF,0xFF,
    // Page 1 (middle 8 rows): button grid lines
    0xFF,0x81,0x81,0xFF,0x81,0x81,0xFF,0x81,
    0x81,0xFF,0x81,0x81,0xFF,0x81,0x81,0xFF,
    0x81,0x81,0xFF,0x81,0x81,0xFF,0xFF,0xFF,
    // Page 2 (bottom 8 rows): bottom button row + base
    0xFF,0x81,0x81,0xFF,0x81,0x81,0xFF,0x81,
    0x81,0xFF,0x81,0x81,0xFF,0x81,0x81,0xFF,
    0x81,0x81,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
};

static const char PROGMEM bmp_game[72]={
    0x00,0xF0,0xFC,0xFE,0xFF,0x0F,0x07,0x07,0x0F,0xFF,0xFE,0xFC,
    0xF0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0xFF,0xFF,0xFF,0xFF,0xE0,0xC0,0xC0,0xE0,0xFF,0xFF,0xFF,
    0xFF,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x0F,0x3F,0x7F,0xFF,0xF0,0xE0,0xE0,0xF0,0xFF,0x7F,0x3F,
    0x0F,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

// ─── Rotating torus — cheap-math 4D projection ────────────────
// Math budget per frame: all integer.
//   - 128-entry sin LUT (256 bytes)
//   - 96 vertices, parameterized as (u_idx, v_idx) into sin_lut
//   - Rotation: integer matrix mult with 8.8 fixed point
//   - Projection: simple perspective divide using int32
//   - Per-frame work: ~96 verts × ~30 ops = ~3000 ops, well under budget
static const int8_t PROGMEM sin_lut[128] = {
       0,    6,   12,   19,   25,   31,   37,   43,   49,   54,   60,   65,   71,   76,   81,   85,
      90,   94,   98,  102,  106,  109,  112,  115,  117,  120,  122,  123,  125,  126,  126,  127,
     127,  127,  126,  126,  125,  123,  122,  120,  117,  115,  112,  109,  106,  102,   98,   94,
      90,   85,   81,   76,   71,   65,   60,   54,   49,   43,   37,   31,   25,   19,   12,    6,
       0,   -6,  -12,  -19,  -25,  -31,  -37,  -43,  -49,  -54,  -60,  -65,  -71,  -76,  -81,  -85,
     -90,  -94,  -98, -102, -106, -109, -112, -115, -117, -120, -122, -123, -125, -126, -126, -127,
    -127, -127, -126, -126, -125, -123, -122, -120, -117, -115, -112, -109, -106, -102,  -98,  -94,
     -90,  -85,  -81,  -76,  -71,  -65,  -60,  -54,  -49,  -43,  -37,  -31,  -25,  -19,  -12,   -6,
};

// Inline sin/cos via LUT — index wraps every 128 (one full revolution)
static inline int16_t lut_sin(uint8_t i) { return (int16_t)(int8_t)pgm_read_byte(&sin_lut[i & 127]); }
static inline int16_t lut_cos(uint8_t i) { return lut_sin((uint8_t)(i + 32)); }

// 96 vertex parameter table: each entry is (u_idx, v_idx)
static const uint8_t PROGMEM torus_verts[96][2] = {
    {  0,  0}, {  0, 16}, {  0, 32}, {  0, 48}, {  0, 64}, {  0, 80}, {  0, 96}, {  0,112},
    { 10,  0}, { 10, 16}, { 10, 32}, { 10, 48}, { 10, 64}, { 10, 80}, { 10, 96}, { 10,112},
    { 21,  0}, { 21, 16}, { 21, 32}, { 21, 48}, { 21, 64}, { 21, 80}, { 21, 96}, { 21,112},
    { 32,  0}, { 32, 16}, { 32, 32}, { 32, 48}, { 32, 64}, { 32, 80}, { 32, 96}, { 32,112},
    { 42,  0}, { 42, 16}, { 42, 32}, { 42, 48}, { 42, 64}, { 42, 80}, { 42, 96}, { 42,112},
    { 53,  0}, { 53, 16}, { 53, 32}, { 53, 48}, { 53, 64}, { 53, 80}, { 53, 96}, { 53,112},
    { 64,  0}, { 64, 16}, { 64, 32}, { 64, 48}, { 64, 64}, { 64, 80}, { 64, 96}, { 64,112},
    { 74,  0}, { 74, 16}, { 74, 32}, { 74, 48}, { 74, 64}, { 74, 80}, { 74, 96}, { 74,112},
    { 85,  0}, { 85, 16}, { 85, 32}, { 85, 48}, { 85, 64}, { 85, 80}, { 85, 96}, { 85,112},
    { 96,  0}, { 96, 16}, { 96, 32}, { 96, 48}, { 96, 64}, { 96, 80}, { 96, 96}, { 96,112},
    {106,  0}, {106, 16}, {106, 32}, {106, 48}, {106, 64}, {106, 80}, {106, 96}, {106,112},
    {117,  0}, {117, 16}, {117, 32}, {117, 48}, {117, 64}, {117, 80}, {117, 96}, {117,112},
};
#define TORUS_VERT_COUNT 96
#define TORUS_MAJOR_R    40   // major radius (8.8 fixed = 40 = 0.156 in display units)
#define TORUS_MINOR_R    16   // minor radius

// Rotation angles — advance each frame for "4D-feel" multi-axis motion
static uint8_t torus_rot_x = 0;
static uint8_t torus_rot_y = 0;
static uint8_t torus_rot_z = 0;

// Render the torus into a 32×32 region at the top of the OLED.
// In OLED_ROTATION_270 the panel is 32 wide × 128 tall, so this fills
// the top 32 rows = top 25% of the screen.
//
// Algorithm:
//   For each vertex (u, v):
//     1. Compute 3D position on torus surface:
//          x = (R + r·cos(v)) · cos(u)
//          y = (R + r·cos(v)) · sin(u)
//          z = r·sin(v)
//     2. Rotate around X, Y, Z by torus_rot_*
//     3. Project to 2D with simple perspective divide
//     4. Plot pixel
//
// All math is integer. Coordinates are 8.8 fixed point internally,
// truncated to pixel coordinates at the end.
static void draw_torus(uint8_t origin_row) {
    uint8_t rx = torus_rot_x;
    uint8_t ry = torus_rot_y;
    uint8_t rz = torus_rot_z;

    int16_t cos_rx = lut_cos(rx), sin_rx = lut_sin(rx);
    int16_t cos_ry = lut_cos(ry), sin_ry = lut_sin(ry);
    int16_t cos_rz = lut_cos(rz), sin_rz = lut_sin(rz);

    for (uint8_t i = 0; i < TORUS_VERT_COUNT; i++) {
        uint8_t u_idx = pgm_read_byte(&torus_verts[i][0]);
        uint8_t v_idx = pgm_read_byte(&torus_verts[i][1]);

        // 1) Torus parametric position (values scaled to ~ ±56)
        int16_t cos_u = lut_cos(u_idx);
        int16_t sin_u = lut_sin(u_idx);
        int16_t cos_v = lut_cos(v_idx);
        int16_t sin_v = lut_sin(v_idx);

        // tube_x = (R + r·cos_v/127); tube_z = r·sin_v/127
        int16_t tube_x = TORUS_MAJOR_R + ((TORUS_MINOR_R * cos_v) >> 7);
        int16_t tube_z = (TORUS_MINOR_R * sin_v) >> 7;

        int16_t x = (tube_x * cos_u) >> 7;
        int16_t y = (tube_x * sin_u) >> 7;
        int16_t z = tube_z;

        // 2) Rotate around X
        int16_t y1 = ((y * cos_rx) - (z * sin_rx)) >> 7;
        int16_t z1 = ((y * sin_rx) + (z * cos_rx)) >> 7;
        int16_t x1 = x;
        // Rotate around Y
        int16_t x2 = ((x1 * cos_ry) + (z1 * sin_ry)) >> 7;
        int16_t z2 = ((-x1 * sin_ry) + (z1 * cos_ry)) >> 7;
        int16_t y2 = y1;
        // Rotate around Z
        int16_t x3 = ((x2 * cos_rz) - (y2 * sin_rz)) >> 7;
        int16_t y3 = ((x2 * sin_rz) + (y2 * cos_rz)) >> 7;
        int16_t z3 = z2;

        // 3) Perspective divide — fake 4D by varying viewer distance
        // viewer_dist = 80 + small wobble (this gives the "4D" feel)
        int16_t viewer_dist = 80 + (lut_sin((uint8_t)(rx + ry)) >> 3);
        int16_t denom = viewer_dist - z3;
        if (denom <= 8) denom = 8;   // safety: avoid div-by-near-zero

        int16_t px = ((int32_t)x3 * 32) / denom + 16;  // center at col 16
        int16_t py = ((int32_t)y3 * 32) / denom + 16;  // center at row 16 within 32-row region

        // 4) Plot if inside the 32×32 area
        if (px >= 0 && px < 32 && py >= 0 && py < 32) {
            oled_write_pixel((uint8_t)px, origin_row + (uint8_t)py, true);
        }
    }
}

// Tick rotation angles — irrational ratios keep the motion non-repeating
static void torus_tick(void) {
    torus_rot_x += 1;
    torus_rot_y += 2;
    torus_rot_z += 3;
}



// ─── Pulsating Sphere (SYM layer) ─────────────────────────────
// 96-vertex sphere with radius modulated by sin LUT. Same 3D math
// kernel as the torus: integer 8.8 fixed point, sin_lut for trig,
// XYZ rotation + perspective divide for projection.
//
// "Pulsating" = the sphere's radius scales sinusoidally per frame,
// expanding and contracting like a beating heart.
//
// Flash cost: 192 bytes for vertex table.

#define SPHERE_VERT_COUNT 96
static const uint8_t PROGMEM sphere_verts[SPHERE_VERT_COUNT][2] = {
    {  0,  0}, {  0, 16}, {  0, 32}, {  0, 48},
    {  0, 64}, {  0, 80}, {  0, 96}, {  0,112},
    {  5,  0}, {  5, 16}, {  5, 32}, {  5, 48},
    {  5, 64}, {  5, 80}, {  5, 96}, {  5,112},
    { 11,  0}, { 11, 16}, { 11, 32}, { 11, 48},
    { 11, 64}, { 11, 80}, { 11, 96}, { 11,112},
    { 17,  0}, { 17, 16}, { 17, 32}, { 17, 48},
    { 17, 64}, { 17, 80}, { 17, 96}, { 17,112},
    { 23,  0}, { 23, 16}, { 23, 32}, { 23, 48},
    { 23, 64}, { 23, 80}, { 23, 96}, { 23,112},
    { 29,  0}, { 29, 16}, { 29, 32}, { 29, 48},
    { 29, 64}, { 29, 80}, { 29, 96}, { 29,112},
    { 34,  0}, { 34, 16}, { 34, 32}, { 34, 48},
    { 34, 64}, { 34, 80}, { 34, 96}, { 34,112},
    { 40,  0}, { 40, 16}, { 40, 32}, { 40, 48},
    { 40, 64}, { 40, 80}, { 40, 96}, { 40,112},
    { 46,  0}, { 46, 16}, { 46, 32}, { 46, 48},
    { 46, 64}, { 46, 80}, { 46, 96}, { 46,112},
    { 52,  0}, { 52, 16}, { 52, 32}, { 52, 48},
    { 52, 64}, { 52, 80}, { 52, 96}, { 52,112},
    { 58,  0}, { 58, 16}, { 58, 32}, { 58, 48},
    { 58, 64}, { 58, 80}, { 58, 96}, { 58,112},
    { 64,  0}, { 64, 16}, { 64, 32}, { 64, 48},
    { 64, 64}, { 64, 80}, { 64, 96}, { 64,112},
};

// Independent rotation + pulse angles for SYM
static uint8_t sph_rot_x  = 16;
static uint8_t sph_rot_y  = 32;
static uint8_t sph_pulse  = 0;

#define SPHERE_BASE_R 28   // base radius in 8.8 fixed (28 = ~0.44 of 64)
#define SPHERE_PULSE_AMP 12 // amplitude of radius pulsation

static void draw_sphere(uint8_t origin_row) {
    uint8_t rx = sph_rot_x;
    uint8_t ry = sph_rot_y;
    
    int16_t cos_rx = lut_cos(rx), sin_rx = lut_sin(rx);
    int16_t cos_ry = lut_cos(ry), sin_ry = lut_sin(ry);
    
    // Current radius: base + amplitude * sin(pulse_angle)
    // Scale: sin returns -128..127, so pulse_amp must be small
    int16_t radius = SPHERE_BASE_R + ((SPHERE_PULSE_AMP * lut_sin(sph_pulse)) >> 7);
    if (radius < 8) radius = 8;
    
    for (uint8_t i = 0; i < SPHERE_VERT_COUNT; i++) {
        uint8_t lat_idx = pgm_read_byte(&sphere_verts[i][0]);
        uint8_t lon_idx = pgm_read_byte(&sphere_verts[i][1]);
        
        // Spherical to cartesian
        // sin(lat) gives equatorial component (radius in xy plane)
        // cos(lat) gives z component (vertical)
        int16_t sin_lat = lut_sin(lat_idx);
        int16_t cos_lat = lut_cos(lat_idx);
        int16_t sin_lon = lut_sin(lon_idx);
        int16_t cos_lon = lut_cos(lon_idx);
        
        // Vertex on unit sphere, scaled by radius
        int16_t x = (radius * ((sin_lat * cos_lon) >> 7)) >> 7;
        int16_t y = (radius * ((sin_lat * sin_lon) >> 7)) >> 7;
        int16_t z = (radius * cos_lat) >> 7;
        
        // Rotate around X
        int16_t y1 = ((y * cos_rx) - (z * sin_rx)) >> 7;
        int16_t z1 = ((y * sin_rx) + (z * cos_rx)) >> 7;
        int16_t x1 = x;
        // Rotate around Y
        int16_t x2 = ((x1 * cos_ry) + (z1 * sin_ry)) >> 7;
        int16_t z2 = ((-x1 * sin_ry) + (z1 * cos_ry)) >> 7;
        int16_t y2 = y1;
        
        // Perspective project
        int16_t viewer_dist = 80;
        int16_t denom = viewer_dist - z2;
        if (denom <= 8) denom = 8;
        
        int16_t px = ((int32_t)x2 * 40) / denom + 16;
        int16_t py = ((int32_t)y2 * 40) / denom + 16;
        
        if (px >= 0 && px < 32 && py >= 0 && py < 32) {
            oled_write_pixel((uint8_t)px, origin_row + (uint8_t)py, true);
        }
    }
}

static void sphere_tick(void) {
    sph_rot_x += 1;
    sph_rot_y += 2;
    sph_pulse += 3;  // pulse rate
}


// ─── 4D Tesseract (NAV layer) ────────────────────────────────
// 16 vertices, 32 edges. Rotated through 4D planes (XW, YW, ZW)
// in addition to standard 3D rotations, then projected to 2D.
// All integer math — uses the sin_lut already defined for the torus.
//
// Math budget per frame: 16 vert projections + 32 line draws ~= 5000 ops.
// Well under the 50ms QMK task budget on RP2040 @ 133MHz.

static const int8_t PROGMEM tess_verts[16][4] = {
    { -64, -64, -64, -64},
    {  64, -64, -64, -64},
    { -64,  64, -64, -64},
    {  64,  64, -64, -64},
    { -64, -64,  64, -64},
    {  64, -64,  64, -64},
    { -64,  64,  64, -64},
    {  64,  64,  64, -64},
    { -64, -64, -64,  64},
    {  64, -64, -64,  64},
    { -64,  64, -64,  64},
    {  64,  64, -64,  64},
    { -64, -64,  64,  64},
    {  64, -64,  64,  64},
    { -64,  64,  64,  64},
    {  64,  64,  64,  64},
};

static const uint8_t PROGMEM tess_edges[32][2] = {
    { 0, 1},
    { 0, 2},
    { 0, 4},
    { 0, 8},
    { 1, 3},
    { 1, 5},
    { 1, 9},
    { 2, 3},
    { 2, 6},
    { 2,10},
    { 3, 7},
    { 3,11},
    { 4, 5},
    { 4, 6},
    { 4,12},
    { 5, 7},
    { 5,13},
    { 6, 7},
    { 6,14},
    { 7,15},
    { 8, 9},
    { 8,10},
    { 8,12},
    { 9,11},
    { 9,13},
    {10,11},
    {10,14},
    {11,15},
    {12,13},
    {12,14},
    {13,15},
    {14,15},
};


// Rotation angles for 4D — six possible rotation planes in 4D:
// XY, XZ, XW, YZ, YW, ZW. We use four to keep things lively.
static uint8_t tess_rot_xy = 0;
static uint8_t tess_rot_xw = 0;
static uint8_t tess_rot_yz = 0;
static uint8_t tess_rot_zw = 0;

// Drawing area: 32×32 region at top of OLED (rows 0..31)
#define TESS_X_CENTER 16
#define TESS_Y_CENTER 16
#define TESS_DRAW_W 32
#define TESS_DRAW_H 32

// Bresenham line draw — clipped to draw region
static void tess_draw_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1) {
    int16_t dx = x1 > x0 ? x1 - x0 : x0 - x1;
    int16_t dy = y1 > y0 ? y1 - y0 : y0 - y1;
    int16_t sx = x0 < x1 ? 1 : -1;
    int16_t sy = y0 < y1 ? 1 : -1;
    int16_t err = (dx > dy ? dx : -dy) / 2;
    int16_t e2;

    while (1) {
        if (x0 >= 0 && x0 < TESS_DRAW_W && y0 >= 0 && y0 < TESS_DRAW_H) {
            oled_write_pixel((uint8_t)x0, (uint8_t)y0, true);
        }
        if (x0 == x1 && y0 == y1) break;
        e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 <  dy) { err += dx; y0 += sy; }
    }
}

// Project a single 4D vertex to 2D screen coordinates.
// Returns the 2D point; performs:
//   1. XW rotation in 4D (the "hypercube folding" effect)
//   2. ZW rotation in 4D
//   3. Project 4D->3D by perspective divide on W
//   4. XY/YZ rotation in 3D
//   5. Project 3D->2D by perspective divide on Z
static void tess_project(int8_t vx, int8_t vy, int8_t vz, int8_t vw,
                         int16_t *out_x, int16_t *out_y) {
    int16_t x = vx, y = vy, z = vz, w = vw;

    // ── 4D rotation in XW plane ──
    int16_t cos_xw = lut_cos(tess_rot_xw);
    int16_t sin_xw = lut_sin(tess_rot_xw);
    int16_t x1 = (x * cos_xw - w * sin_xw) >> 7;
    int16_t w1 = (x * sin_xw + w * cos_xw) >> 7;

    // ── 4D rotation in YW plane ──
    int16_t cos_yw = lut_cos(tess_rot_yz);  // reused for variety
    int16_t sin_yw = lut_sin(tess_rot_yz);
    int16_t y1 = (y * cos_yw - w1 * sin_yw) >> 7;
    int16_t w2 = (y * sin_yw + w1 * cos_yw) >> 7;

    // ── 4D rotation in ZW plane ──
    int16_t cos_zw = lut_cos(tess_rot_zw);
    int16_t sin_zw = lut_sin(tess_rot_zw);
    int16_t z1 = (z * cos_zw - w2 * sin_zw) >> 7;
    // w not needed past this point — discard

    // ── Project 4D -> 3D (perspective divide on collapsed W) ──
    // viewer_w_dist constant — adjust for "4D zoom"
    int16_t w_dist = 200;
    int16_t scale4d = w_dist - (w2 >> 2);  // small W influence on scale
    if (scale4d < 32) scale4d = 32;
    int16_t x3 = (int32_t)x1 * 96 / scale4d;
    int16_t y3 = (int32_t)y1 * 96 / scale4d;
    int16_t z3 = (int32_t)z1 * 96 / scale4d;

    // ── 3D rotation in XY plane (Z axis) ──
    int16_t cos_xy = lut_cos(tess_rot_xy);
    int16_t sin_xy = lut_sin(tess_rot_xy);
    int16_t x4 = (x3 * cos_xy - y3 * sin_xy) >> 7;
    int16_t y4 = (x3 * sin_xy + y3 * cos_xy) >> 7;
    int16_t z4 = z3;

    // ── Project 3D -> 2D (perspective divide on Z) ──
    int16_t cam_z = 96;
    int16_t denom = cam_z - z4;
    if (denom < 16) denom = 16;
    *out_x = (int32_t)x4 * 16 / denom + TESS_X_CENTER;
    *out_y = (int32_t)y4 * 16 / denom + TESS_Y_CENTER;
}

static void tess_draw(uint8_t origin_row) {
    // Clear region
    for (uint8_t r = origin_row; r < origin_row + TESS_DRAW_H; r++) {
        for (uint8_t c = 0; c < TESS_DRAW_W; c++) {
            oled_write_pixel(c, r, false);
        }
    }

    // Project all 16 vertices to screen coords
    int16_t sx[16], sy[16];
    for (uint8_t i = 0; i < 16; i++) {
        int8_t vx = pgm_read_byte(&tess_verts[i][0]);
        int8_t vy = pgm_read_byte(&tess_verts[i][1]);
        int8_t vz = pgm_read_byte(&tess_verts[i][2]);
        int8_t vw = pgm_read_byte(&tess_verts[i][3]);
        int16_t x, y;
        tess_project(vx, vy, vz, vw, &x, &y);
        sx[i] = x;
        sy[i] = y + origin_row;
    }

    // Draw all 32 edges
    for (uint8_t e = 0; e < 32; e++) {
        uint8_t a = pgm_read_byte(&tess_edges[e][0]);
        uint8_t b = pgm_read_byte(&tess_edges[e][1]);
        tess_draw_line(sx[a], sy[a], sx[b], sy[b]);
    }
}

// Tick all four rotation angles — different rates keep motion non-repeating
static void tess_tick(void) {
    tess_rot_xy += 1;
    tess_rot_xw += 2;
    tess_rot_yz += 1;
    tess_rot_zw += 3;
}



// ─── Helix Ring (GAME layer) ──────────────────────────────────
// 80 vertices forming a helical coil bent into a closed ring
// (imagine a slinky shaped like a donut). 
// 
// Parametric: 
//   x = (R_major + R_minor*cos(spiral)) * cos(theta)
//   y = (R_major + R_minor*cos(spiral)) * sin(theta)
//   z = R_minor * sin(spiral)
// where spiral = SPIRAL_TURNS * theta — the helix winds tightly
// around the major torus axis.
//
// All integer 8.8 fixed-point math. Same projection kernel as
// the torus/sphere/tesseract. Replaces the Doom shotgun animation.

#define HELIX_VERT_COUNT 80
static const uint8_t PROGMEM helix_verts[HELIX_VERT_COUNT][2] = {
    {  0,  0}, {  1,  9}, {  3, 19}, {  4, 28},
    {  6, 38}, {  8, 48}, {  9, 57}, { 11, 67},
    { 12, 76}, { 14, 86}, { 16, 96}, { 17,105},
    { 19,115}, { 20,124}, { 22,  6}, { 24, 16},
    { 25, 25}, { 27, 35}, { 28, 44}, { 30, 54},
    { 32, 64}, { 33, 73}, { 35, 83}, { 36, 92},
    { 38,102}, { 40,112}, { 41,121}, { 43,  3},
    { 44, 12}, { 46, 22}, { 48, 32}, { 49, 41},
    { 51, 51}, { 52, 60}, { 54, 70}, { 56, 80},
    { 57, 89}, { 59, 99}, { 60,108}, { 62,118},
    { 64,  0}, { 65,  9}, { 67, 19}, { 68, 28},
    { 70, 38}, { 72, 48}, { 73, 57}, { 75, 67},
    { 76, 76}, { 78, 86}, { 80, 96}, { 81,105},
    { 83,115}, { 84,124}, { 86,  6}, { 88, 16},
    { 89, 25}, { 91, 35}, { 92, 44}, { 94, 54},
    { 96, 64}, { 97, 73}, { 99, 83}, {100, 92},
    {102,102}, {104,112}, {105,121}, {107,  3},
    {108, 12}, {110, 22}, {112, 32}, {113, 41},
    {115, 51}, {116, 60}, {118, 70}, {120, 80},
    {121, 89}, {123, 99}, {124,108}, {126,118},
};

#define HELIX_R_MAJOR 30  // big ring radius
#define HELIX_R_MINOR 14  // helix coil radius

static uint8_t helix_rot_x = 24;
static uint8_t helix_rot_y = 8;
static uint8_t helix_rot_z = 0;

static void draw_helix(uint8_t origin_row) {
    uint8_t rx = helix_rot_x;
    uint8_t ry = helix_rot_y;
    uint8_t rz = helix_rot_z;
    
    int16_t cos_rx = lut_cos(rx), sin_rx = lut_sin(rx);
    int16_t cos_ry = lut_cos(ry), sin_ry = lut_sin(ry);
    int16_t cos_rz = lut_cos(rz), sin_rz = lut_sin(rz);
    
    for (uint8_t i = 0; i < HELIX_VERT_COUNT; i++) {
        uint8_t theta_idx = pgm_read_byte(&helix_verts[i][0]);
        uint8_t spiral_idx = pgm_read_byte(&helix_verts[i][1]);
        
        int16_t cos_t = lut_cos(theta_idx);
        int16_t sin_t = lut_sin(theta_idx);
        int16_t cos_s = lut_cos(spiral_idx);
        int16_t sin_s = lut_sin(spiral_idx);
        
        // Position on the helix in 3D space
        int16_t coil_off_x = (HELIX_R_MINOR * cos_s) >> 7;  // distance from torus center plane
        int16_t coil_z     = (HELIX_R_MINOR * sin_s) >> 7;
        int16_t radial = HELIX_R_MAJOR + coil_off_x;
        
        int16_t x = (radial * cos_t) >> 7;
        int16_t y = (radial * sin_t) >> 7;
        int16_t z = coil_z;
        
        // 3D rotations
        int16_t y1 = ((y * cos_rx) - (z * sin_rx)) >> 7;
        int16_t z1 = ((y * sin_rx) + (z * cos_rx)) >> 7;
        int16_t x1 = x;
        int16_t x2 = ((x1 * cos_ry) + (z1 * sin_ry)) >> 7;
        int16_t z2 = ((-x1 * sin_ry) + (z1 * cos_ry)) >> 7;
        int16_t y2 = y1;
        int16_t x3 = ((x2 * cos_rz) - (y2 * sin_rz)) >> 7;
        int16_t y3 = ((x2 * sin_rz) + (y2 * cos_rz)) >> 7;
        int16_t z3 = z2;
        
        // Perspective project
        int16_t viewer_dist = 90;
        int16_t denom = viewer_dist - z3;
        if (denom <= 8) denom = 8;
        
        int16_t px = ((int32_t)x3 * 28) / denom + 16;
        int16_t py = ((int32_t)y3 * 28) / denom + 16;
        
        if (px >= 0 && px < 32 && py >= 0 && py < 32) {
            oled_write_pixel((uint8_t)px, origin_row + (uint8_t)py, true);
        }
    }
}

static void helix_tick(void) {
    helix_rot_x += 1;
    helix_rot_y += 3;
    helix_rot_z += 2;
}



// ─── Möbius Strip (NUM layer) ─────────────────────────────────
// Non-orientable surface — a band with a half-twist. 64 vertices
// sampled as 16 around the loop × 4 across the width.
//
// Parametric (standard Möbius immersion in 3D):
//   x = (R + v*cos(u/2)) * cos(u)
//   y = (R + v*cos(u/2)) * sin(u)
//   z = v * sin(u/2)
//
// The u/2 inside the cos/sin is what creates the half-twist —
// after traveling around the full loop (u: 0 → 2π), the strip
// flips inside out before returning to start.
//
// Same projection kernel as torus/sphere/helix. Integer 8.8 fixed.
// Replaces the katakana matrix rain on NUM layer.

#define MOBIUS_VERT_COUNT 64
static const uint8_t PROGMEM mobius_u[MOBIUS_VERT_COUNT] = {
      0,   0,   0,   0,   8,   8,   8,   8,
     16,  16,  16,  16,  24,  24,  24,  24,
     32,  32,  32,  32,  40,  40,  40,  40,
     48,  48,  48,  48,  56,  56,  56,  56,
     64,  64,  64,  64,  72,  72,  72,  72,
     80,  80,  80,  80,  88,  88,  88,  88,
     96,  96,  96,  96, 104, 104, 104, 104,
    112, 112, 112, 112, 120, 120, 120, 120,
};
static const int8_t PROGMEM mobius_v[MOBIUS_VERT_COUNT] = {
     -3,  -1,   1,   3,  -3,  -1,   1,   3,
     -3,  -1,   1,   3,  -3,  -1,   1,   3,
     -3,  -1,   1,   3,  -3,  -1,   1,   3,
     -3,  -1,   1,   3,  -3,  -1,   1,   3,
     -3,  -1,   1,   3,  -3,  -1,   1,   3,
     -3,  -1,   1,   3,  -3,  -1,   1,   3,
     -3,  -1,   1,   3,  -3,  -1,   1,   3,
     -3,  -1,   1,   3,  -3,  -1,   1,   3,
};

#define MOBIUS_R         34  // major radius
#define MOBIUS_HALFWIDTH 4   // half the strip's width (scales the v signs)

static uint8_t mob_rot_x = 8;
static uint8_t mob_rot_y = 16;
static uint8_t mob_rot_z = 0;

static void draw_mobius(uint8_t origin_row) {
    uint8_t rx = mob_rot_x, ry = mob_rot_y, rz = mob_rot_z;
    int16_t cos_rx = lut_cos(rx), sin_rx = lut_sin(rx);
    int16_t cos_ry = lut_cos(ry), sin_ry = lut_sin(ry);
    int16_t cos_rz = lut_cos(rz), sin_rz = lut_sin(rz);
    
    for (uint8_t i = 0; i < MOBIUS_VERT_COUNT; i++) {
        uint8_t u = pgm_read_byte(&mobius_u[i]);
        int8_t  v_sign = (int8_t)pgm_read_byte(&mobius_v[i]);
        // v scaled to actual width (v_sign is -3,-1,1,3 — divide by 3 to map to ±halfwidth)
        int16_t v = (v_sign * MOBIUS_HALFWIDTH) / 3;
        
        // u/2 for the half-twist — but u is 0..127 representing 0..2π,
        // so u/2 in LUT terms is u>>1
        uint8_t u_half = u >> 1;
        int16_t cos_u  = lut_cos(u);
        int16_t sin_u  = lut_sin(u);
        int16_t cos_uh = lut_cos(u_half);
        int16_t sin_uh = lut_sin(u_half);
        
        // tube_r = R + v*cos(u/2)
        int16_t tube_r = MOBIUS_R + ((v * cos_uh) >> 7);
        // z = v * sin(u/2)
        int16_t z = (v * sin_uh) >> 7;
        
        int16_t x = (tube_r * cos_u) >> 7;
        int16_t y = (tube_r * sin_u) >> 7;
        
        // Standard 3D rotation + perspective
        int16_t y1 = ((y * cos_rx) - (z * sin_rx)) >> 7;
        int16_t z1 = ((y * sin_rx) + (z * cos_rx)) >> 7;
        int16_t x1 = x;
        int16_t x2 = ((x1 * cos_ry) + (z1 * sin_ry)) >> 7;
        int16_t z2 = ((-x1 * sin_ry) + (z1 * cos_ry)) >> 7;
        int16_t y2 = y1;
        int16_t x3 = ((x2 * cos_rz) - (y2 * sin_rz)) >> 7;
        int16_t y3 = ((x2 * sin_rz) + (y2 * cos_rz)) >> 7;
        int16_t z3 = z2;
        
        int16_t viewer_dist = 90;
        int16_t denom = viewer_dist - z3;
        if (denom <= 8) denom = 8;
        
        int16_t px = ((int32_t)x3 * 28) / denom + 16;
        int16_t py = ((int32_t)y3 * 28) / denom + 16;
        
        if (px >= 0 && px < 32 && py >= 0 && py < 32) {
            oled_write_pixel((uint8_t)px, origin_row + (uint8_t)py, true);
        }
    }
}

static void mobius_tick(void) {
    mob_rot_x += 1;
    mob_rot_y += 2;
    mob_rot_z += 1;
}



// ─── Klein Bottle (WIN layer) ─────────────────────────────────
// Non-orientable surface (no inside/outside distinction).
// Uses the "figure-8 immersion" — the standard 3D representation
// since the true Klein bottle requires 4D to exist without
// self-intersection.
//
// Parametric:
//   tube_r = R + cos(u/2)*sin(v) - sin(u/2)*sin(2v)
//   x = tube_r * cos(u)
//   y = tube_r * sin(u)
//   z = sin(u/2)*sin(v) + cos(u/2)*sin(2v)
//
// 128 vertices (16 around u × 8 around v). Same projection.
// Replaces the Windows flag bitmap animation on WIN layer.

#define KLEIN_VERT_COUNT 128
static const uint8_t PROGMEM klein_verts[KLEIN_VERT_COUNT][2] = {
    {  0,  0}, {  0, 16}, {  0, 32}, {  0, 48},
    {  0, 64}, {  0, 80}, {  0, 96}, {  0,112},
    {  8,  0}, {  8, 16}, {  8, 32}, {  8, 48},
    {  8, 64}, {  8, 80}, {  8, 96}, {  8,112},
    { 16,  0}, { 16, 16}, { 16, 32}, { 16, 48},
    { 16, 64}, { 16, 80}, { 16, 96}, { 16,112},
    { 24,  0}, { 24, 16}, { 24, 32}, { 24, 48},
    { 24, 64}, { 24, 80}, { 24, 96}, { 24,112},
    { 32,  0}, { 32, 16}, { 32, 32}, { 32, 48},
    { 32, 64}, { 32, 80}, { 32, 96}, { 32,112},
    { 40,  0}, { 40, 16}, { 40, 32}, { 40, 48},
    { 40, 64}, { 40, 80}, { 40, 96}, { 40,112},
    { 48,  0}, { 48, 16}, { 48, 32}, { 48, 48},
    { 48, 64}, { 48, 80}, { 48, 96}, { 48,112},
    { 56,  0}, { 56, 16}, { 56, 32}, { 56, 48},
    { 56, 64}, { 56, 80}, { 56, 96}, { 56,112},
    { 64,  0}, { 64, 16}, { 64, 32}, { 64, 48},
    { 64, 64}, { 64, 80}, { 64, 96}, { 64,112},
    { 72,  0}, { 72, 16}, { 72, 32}, { 72, 48},
    { 72, 64}, { 72, 80}, { 72, 96}, { 72,112},
    { 80,  0}, { 80, 16}, { 80, 32}, { 80, 48},
    { 80, 64}, { 80, 80}, { 80, 96}, { 80,112},
    { 88,  0}, { 88, 16}, { 88, 32}, { 88, 48},
    { 88, 64}, { 88, 80}, { 88, 96}, { 88,112},
    { 96,  0}, { 96, 16}, { 96, 32}, { 96, 48},
    { 96, 64}, { 96, 80}, { 96, 96}, { 96,112},
    {104,  0}, {104, 16}, {104, 32}, {104, 48},
    {104, 64}, {104, 80}, {104, 96}, {104,112},
    {112,  0}, {112, 16}, {112, 32}, {112, 48},
    {112, 64}, {112, 80}, {112, 96}, {112,112},
    {120,  0}, {120, 16}, {120, 32}, {120, 48},
    {120, 64}, {120, 80}, {120, 96}, {120,112},
};

#define KLEIN_R 22

static uint8_t klein_rot_x = 4;
static uint8_t klein_rot_y = 24;
static uint8_t klein_rot_z = 0;

static void draw_klein(uint8_t origin_row) {
    uint8_t rx = klein_rot_x, ry = klein_rot_y, rz = klein_rot_z;
    int16_t cos_rx = lut_cos(rx), sin_rx = lut_sin(rx);
    int16_t cos_ry = lut_cos(ry), sin_ry = lut_sin(ry);
    int16_t cos_rz = lut_cos(rz), sin_rz = lut_sin(rz);
    
    for (uint8_t i = 0; i < KLEIN_VERT_COUNT; i++) {
        uint8_t u = pgm_read_byte(&klein_verts[i][0]);
        uint8_t v = pgm_read_byte(&klein_verts[i][1]);
        
        uint8_t u_half = u >> 1;
        uint8_t v2 = v << 1;  // 2v
        
        int16_t cos_u  = lut_cos(u);
        int16_t sin_u  = lut_sin(u);
        int16_t cos_uh = lut_cos(u_half);
        int16_t sin_uh = lut_sin(u_half);
        int16_t sin_v  = lut_sin(v);
        int16_t sin_v2 = lut_sin(v2);
        
        // tube_r = R + cos(u/2)*sin(v) - sin(u/2)*sin(2v)
        int16_t term1 = (cos_uh * sin_v)  >> 7;
        int16_t term2 = (sin_uh * sin_v2) >> 7;
        int16_t tube_r = KLEIN_R + ((term1 - term2) >> 2);  // scale down a bit
        
        // z = sin(u/2)*sin(v) + cos(u/2)*sin(2v)
        int16_t z_t1 = (sin_uh * sin_v)  >> 7;
        int16_t z_t2 = (cos_uh * sin_v2) >> 7;
        int16_t z = (z_t1 + z_t2) >> 1;
        
        int16_t x = (tube_r * cos_u) >> 7;
        int16_t y = (tube_r * sin_u) >> 7;
        
        // 3D rotation + perspective
        int16_t y1 = ((y * cos_rx) - (z * sin_rx)) >> 7;
        int16_t z1 = ((y * sin_rx) + (z * cos_rx)) >> 7;
        int16_t x1 = x;
        int16_t x2 = ((x1 * cos_ry) + (z1 * sin_ry)) >> 7;
        int16_t z2 = ((-x1 * sin_ry) + (z1 * cos_ry)) >> 7;
        int16_t y2 = y1;
        int16_t x3 = ((x2 * cos_rz) - (y2 * sin_rz)) >> 7;
        int16_t y3 = ((x2 * sin_rz) + (y2 * cos_rz)) >> 7;
        int16_t z3 = z2;
        
        int16_t viewer_dist = 75;
        int16_t denom = viewer_dist - z3;
        if (denom <= 8) denom = 8;
        
        int16_t px = ((int32_t)x3 * 30) / denom + 16;
        int16_t py = ((int32_t)y3 * 30) / denom + 16;
        
        if (px >= 0 && px < 32 && py >= 0 && py < 32) {
            oled_write_pixel((uint8_t)px, origin_row + (uint8_t)py, true);
        }
    }
}

static void klein_tick(void) {
    klein_rot_x += 2;
    klein_rot_y += 1;
    klein_rot_z += 3;
}



// ─── Hopf Fibration (NUMPAD layer) ────────────────────────────
// A Hopf fibration maps points on S^2 (the 2-sphere) to circles
// in 3D space (each circle is a "fiber"). The resulting circles
// are all pairwise linked — any two fibers form a Hopf link.
//
// Implementation: 8 fibers, each a circle parameterized by phi.
// For a base point (alpha, beta) on S^2, the fiber in 3D is a
// circle tilted at angle alpha around an axis determined by beta.
//
// This is a faithful "Hopf-style" rendering — 8 interlinked
// circles that tumble together as a unified structure.
//
// Math: integer 8.8 fixed point throughout. ~128 vertex
// projections + 8 line-loop passes per frame. About 4000 ops
// total — well within the QMK task budget.

#define HOPF_FIBERS 8
#define HOPF_POINTS_PER_FIBER 16
#define HOPF_VERT_COUNT 128

// Each fiber's base point on S^2 as (phi, theta) LUT indices
static const uint8_t PROGMEM hopf_fiber_base[HOPF_FIBERS][2] = {
    { 24, 10},
    { 73, 18},
    {122, 24},
    { 43, 29},
    { 92, 34},
    { 12, 39},
    { 61, 45},
    {110, 53},
};

#define HOPF_R_FIBER  16    // radius of each fiber circle
#define HOPF_R_BASE   10    // radius from origin of fiber center

static uint8_t hopf_rot_x = 0;
static uint8_t hopf_rot_y = 0;
static uint8_t hopf_rot_z = 0;

// Compute a single point on fiber `f` at parameter `phi` (LUT idx)
// Returns 3D position (x, y, z) in 8.8 fixed point.
static void hopf_fiber_point(uint8_t f, uint8_t phi,
                              int16_t *out_x, int16_t *out_y, int16_t *out_z) {
    uint8_t alpha = pgm_read_byte(&hopf_fiber_base[f][0]);
    uint8_t beta  = pgm_read_byte(&hopf_fiber_base[f][1]);

    // Base point on S^2 in 3D:
    //   bx = sin(beta) * cos(alpha)
    //   by = sin(beta) * sin(alpha)
    //   bz = cos(beta)
    int16_t sin_b = lut_sin(beta);
    int16_t cos_b = lut_cos(beta);
    int16_t sin_a = lut_sin(alpha);
    int16_t cos_a = lut_cos(alpha);

    // Center of the fiber circle — base point scaled by HOPF_R_BASE
    int16_t center_x = (HOPF_R_BASE * ((sin_b * cos_a) >> 7)) >> 7;
    int16_t center_y = (HOPF_R_BASE * ((sin_b * sin_a) >> 7)) >> 7;
    int16_t center_z = (HOPF_R_BASE * cos_b) >> 7;

    // Two orthonormal vectors perpendicular to the base point
    // u1 = (-sin(alpha), cos(alpha), 0)
    // u2 = (cos(beta)*cos(alpha), cos(beta)*sin(alpha), -sin(beta))
    int16_t u1_x = -sin_a;
    int16_t u1_y =  cos_a;
    int16_t u1_z =  0;
    int16_t u2_x =  (cos_b * cos_a) >> 7;
    int16_t u2_y =  (cos_b * sin_a) >> 7;
    int16_t u2_z = -sin_b;

    // Fiber point = center + R * (cos(phi)*u1 + sin(phi)*u2)
    int16_t cos_p = lut_cos(phi);
    int16_t sin_p = lut_sin(phi);

    int16_t off_x = ((cos_p * u1_x) + (sin_p * u2_x)) >> 7;
    int16_t off_y = ((cos_p * u1_y) + (sin_p * u2_y)) >> 7;
    int16_t off_z = ((cos_p * u1_z) + (sin_p * u2_z)) >> 7;

    *out_x = center_x + ((HOPF_R_FIBER * off_x) >> 7);
    *out_y = center_y + ((HOPF_R_FIBER * off_y) >> 7);
    *out_z = center_z + ((HOPF_R_FIBER * off_z) >> 7);
}

// Project and plot a 3D point with current rotation state
static void hopf_plot(int16_t x, int16_t y, int16_t z, uint8_t origin_row,
                      int16_t cos_rx, int16_t sin_rx,
                      int16_t cos_ry, int16_t sin_ry,
                      int16_t cos_rz, int16_t sin_rz) {
    // Rotate
    int16_t y1 = ((y * cos_rx) - (z * sin_rx)) >> 7;
    int16_t z1 = ((y * sin_rx) + (z * cos_rx)) >> 7;
    int16_t x1 = x;
    int16_t x2 = ((x1 * cos_ry) + (z1 * sin_ry)) >> 7;
    int16_t z2 = ((-x1 * sin_ry) + (z1 * cos_ry)) >> 7;
    int16_t y2 = y1;
    int16_t x3 = ((x2 * cos_rz) - (y2 * sin_rz)) >> 7;
    int16_t y3 = ((x2 * sin_rz) + (y2 * cos_rz)) >> 7;
    int16_t z3 = z2;

    // Perspective
    int16_t viewer_dist = 70;
    int16_t denom = viewer_dist - z3;
    if (denom <= 8) denom = 8;
    int16_t px = ((int32_t)x3 * 28) / denom + 16;
    int16_t py = ((int32_t)y3 * 28) / denom + 16;

    if (px >= 0 && px < 32 && py >= 0 && py < 32) {
        oled_write_pixel((uint8_t)px, origin_row + (uint8_t)py, true);
    }
}

static void draw_hopf(uint8_t origin_row) {
    uint8_t rx = hopf_rot_x, ry = hopf_rot_y, rz = hopf_rot_z;
    int16_t cos_rx = lut_cos(rx), sin_rx = lut_sin(rx);
    int16_t cos_ry = lut_cos(ry), sin_ry = lut_sin(ry);
    int16_t cos_rz = lut_cos(rz), sin_rz = lut_sin(rz);

    // For each fiber, plot all its points
    for (uint8_t f = 0; f < HOPF_FIBERS; f++) {
        for (uint8_t p = 0; p < HOPF_POINTS_PER_FIBER; p++) {
            uint8_t phi = (p * 128) / HOPF_POINTS_PER_FIBER;
            int16_t x, y, z;
            hopf_fiber_point(f, phi, &x, &y, &z);
            hopf_plot(x, y, z, origin_row,
                      cos_rx, sin_rx, cos_ry, sin_ry, cos_rz, sin_rz);
        }
    }
}

static void hopf_tick(void) {
    hopf_rot_x += 1;
    hopf_rot_y += 2;
    hopf_rot_z += 1;
}


// ─── Matrix rain (NUM and CFG layers) ─────────────────────────
// OLED is 32 wide × 128 tall (rotation 270). At 6×8 font: 5 cols × 16 rows.
// Cadence: 60% faster than typical Matrix rain. Typical rain ticks every
// ~150ms; we tick every 60ms. Three column speed classes (slow/med/fast)
// give depth. State is tiny: 5 columns × {y position, speed class}.

#define MTRX_COLS 5
#define MTRX_ROWS 16    // we paint into top 8 rows (= 64 px top region)
#define MTRX_TOP_ROWS 8

typedef struct {
    uint8_t y;       // current head row (0..MTRX_ROWS-1)
    uint8_t speed;   // 1=slow, 2=medium, 3=fast — rows to advance per tick
    uint8_t tail;    // tail length for fade effect
} mtrx_col_t;

static mtrx_col_t mcols[MTRX_COLS];
static bool mtrx_inited = false;
static uint16_t mtrx_tick_ms = 0;
#define MTRX_TICK_MS 25

// Pseudo-random — xorshift8 (cheap, integer)
static uint8_t prng_state = 0xA3;
static inline uint8_t prng(void) {
    prng_state ^= prng_state << 3;
    prng_state ^= prng_state >> 5;
    prng_state ^= prng_state << 2;
    return prng_state;
}

static void mtrx_init(void) {
    for (uint8_t i = 0; i < MTRX_COLS; i++) {
        mcols[i].y = prng() & 0x0F;             // random start 0-15
        mcols[i].speed = 1 + (prng() % 3);      // 1, 2, or 3
        mcols[i].tail = 3 + (prng() & 0x03);    // 3-6 row tail
    }
    mtrx_inited = true;
}

static void mtrx_draw(void) {
    if (!mtrx_inited) mtrx_init();

    // Tick — only advance if enough ms passed
    mtrx_tick_ms++;
    if (mtrx_tick_ms < (MTRX_TICK_MS / 10)) {
        // Still draw frame but don't advance
    } else {
        mtrx_tick_ms = 0;
        for (uint8_t i = 0; i < MTRX_COLS; i++) {
            mcols[i].y += mcols[i].speed;
            if (mcols[i].y >= MTRX_TOP_ROWS) {
                // Reset column at top with new random params
                mcols[i].y = 0;
                mcols[i].speed = 1 + (prng() % 3);
                mcols[i].tail = 3 + (prng() & 0x03);
            }
        }
    }

    // Render: clear top region, then draw each column's head + tail
    // Top region = rows 0..7 of the 16-row text grid
    for (uint8_t r = 0; r < MTRX_TOP_ROWS; r++) {
        oled_set_cursor(0, r);
        oled_write_P(PSTR("     "), false);  // 5 blanks = clear row
    }
    for (uint8_t i = 0; i < MTRX_COLS; i++) {
        // Head: bright (inverted) digit at y position
        uint8_t y = mcols[i].y;
        if (y < MTRX_TOP_ROWS) {
            oled_set_cursor(i, y);
            char d = '0' + (prng() % 10);
            oled_write_char(d, true);  // inverted = "bright" head
        }
        // Tail: dimmer digits trailing behind
        for (uint8_t t = 1; t < mcols[i].tail; t++) {
            int8_t ty = (int8_t)y - t;
            if (ty < 0) break;
            oled_set_cursor(i, (uint8_t)ty);
            char d = '0' + (prng() % 10);
            oled_write_char(d, false);
        }
    }
}

// ─── WPM tier indicator (BASE layer only, bottom 30%) ─────────
// ≤25:    [ O ]
// 26-99:  [ Ø ]  (O with diagonal slash)
// ≥100:   [ ! ]  (30% larger exclamation, hand-drawn at 8×11)
//
// Brackets animate: each tick draws one more row from bottom upward,
// cycling every 4 frames (~80ms at 20ms tick).

static uint8_t wpm_bracket_frame = 0;

// Draw a left bracket at (x, top_row) — 8 rows tall, filled up to frame_height
static void draw_left_bracket(uint8_t x, uint8_t top_row, uint8_t frame_height) {
    // Vertical bar (rightmost column of bracket region)
    for (uint8_t r = 0; r < frame_height && r < 8; r++) {
        uint8_t row = top_row + 7 - r;  // grow from bottom
        oled_write_pixel(x, row, true);
    }
    // Top and bottom serifs — drawn only when grown enough
    if (frame_height >= 7) {
        oled_write_pixel(x + 1, top_row, true);
        oled_write_pixel(x + 2, top_row, true);
        oled_write_pixel(x + 1, top_row + 7, true);
        oled_write_pixel(x + 2, top_row + 7, true);
    }
}

static void draw_right_bracket(uint8_t x, uint8_t top_row, uint8_t frame_height) {
    for (uint8_t r = 0; r < frame_height && r < 8; r++) {
        uint8_t row = top_row + 7 - r;
        oled_write_pixel(x, row, true);
    }
    if (frame_height >= 7) {
        oled_write_pixel(x - 1, top_row, true);
        oled_write_pixel(x - 2, top_row, true);
        oled_write_pixel(x - 1, top_row + 7, true);
        oled_write_pixel(x - 2, top_row + 7, true);
    }
}

// Draw an O (just the standard 6x8 font char, centered)
static void draw_wpm_O(uint8_t pixel_x, uint8_t pixel_y) {
    // We'll use text mode for this — quicker
    oled_set_cursor(2, 14);  // middle column, bottom area
    oled_write_char('O', false);
}

// Draw an Ø — O with a diagonal slash
static void draw_wpm_O_slash(uint8_t pixel_x, uint8_t pixel_y) {
    oled_set_cursor(2, 14);
    oled_write_char('O', false);
    // Overlay diagonal slash pixels
    for (uint8_t i = 0; i < 8; i++) {
        oled_write_pixel(pixel_x + i, pixel_y + i, true);
    }
}

// Draw an 8x11 exclamation point (30% larger than default 6x8)
static void draw_wpm_bang(uint8_t pixel_x, uint8_t pixel_y) {
    // Vertical bar — 7 rows tall, 2 wide
    for (uint8_t r = 0; r < 7; r++) {
        oled_write_pixel(pixel_x + 3, pixel_y + r, true);
        oled_write_pixel(pixel_x + 4, pixel_y + r, true);
    }
    // Wider top of bar (taper)
    oled_write_pixel(pixel_x + 2, pixel_y + 0, true);
    oled_write_pixel(pixel_x + 5, pixel_y + 0, true);
    oled_write_pixel(pixel_x + 2, pixel_y + 1, true);
    oled_write_pixel(pixel_x + 5, pixel_y + 1, true);
    // Gap row at y+8
    // Dot at bottom (2x2)
    oled_write_pixel(pixel_x + 3, pixel_y + 9, true);
    oled_write_pixel(pixel_x + 4, pixel_y + 9, true);
    oled_write_pixel(pixel_x + 3, pixel_y + 10, true);
    oled_write_pixel(pixel_x + 4, pixel_y + 10, true);
}

// Render the WPM tier indicator at bottom of screen
static void draw_wpm_tier(void) {
    uint8_t wpm = 0;
#ifdef WPM_ENABLE
    wpm = get_current_wpm();
#endif
    // Choose tier
    uint8_t tier = 0;  // 0=O, 1=Ø, 2=!
    if (wpm >= 100)     tier = 2;
    else if (wpm > 25)  tier = 1;
    else                tier = 0;

    // Position: bottom area, pixel rows ~104-118 (oled rows 13-14 of 16)
    uint8_t pixel_y = 108;

    // Bracket grow animation — cycles 4 frames
    wpm_bracket_frame = (wpm_bracket_frame + 1) & 7;
    uint8_t grow = (wpm_bracket_frame >= 4) ? 8 : (wpm_bracket_frame * 2 + 2);

    draw_left_bracket(2, pixel_y, grow);
    draw_right_bracket(29, pixel_y, grow);

    // Center symbol — pixel-positioned
    switch (tier) {
        case 0: draw_wpm_O(12, pixel_y);       break;
        case 1: draw_wpm_O_slash(12, pixel_y); break;
        case 2: draw_wpm_bang(12, pixel_y);    break;
    }
}


// At 32 wide, ~5 chars, we have rows 0-15 to fill
// Draw via text: 0 character is built-in; overlay / via separate row offset
// ─── Windows flag waving animation + status display ──────────
// Used when _WIN layer is active. Layout:
//   Rows 0-2:  Waving Windows flag (24x24 bitmap, 3-frame loop)
//   Row 4:     "WIN" label
//   Row 6:     CAPS / NUM indicators
//   Row 8-9:   CTL / SFT / ALT / GUI mod indicators
//   Row 11-12: WPM display

// Doom shotgun frame counter

// Status line: layer name + mods, drawn at row 8 (middle 20%)
static void draw_status_line(uint8_t layer) {
    oled_set_cursor(0, 8);
    switch (layer) {
        case _BASE:   oled_write_P(PSTR("BASE "), false); break;
        case _NUM:    oled_write_P(PSTR("NUM  "), false); break;
        case _SYM:    oled_write_P(PSTR("SYM  "), false); break;
        case _NAV:    oled_write_P(PSTR("NAV  "), false); break;
        case _CFG:    oled_write_P(PSTR("CFG  "), false); break;
        case _CAT:    oled_write_P(PSTR("CAT  "), true);  break;
        case _GAME:   oled_write_P(PSTR("GAME "), false); break;
        case _NUMPAD: oled_write_P(PSTR("NPAD "), true);  break;
        default:      oled_write_P(PSTR("---- "), false); break;
    }
    // Mods at row 10
    uint8_t mods = get_mods() | get_oneshot_mods();
    oled_set_cursor(0, 10);
    oled_write_P(PSTR("C"), (mods & MOD_MASK_CTRL)  ? true : false);
    oled_write_P(PSTR("A"), (mods & MOD_MASK_ALT)   ? true : false);
    oled_write_P(PSTR("S"), (mods & MOD_MASK_SHIFT) ? true : false);
    oled_write_P(PSTR("G"), (mods & MOD_MASK_GUI)   ? true : false);
}

bool oled_task_user(void) {
    uint8_t layer = get_highest_layer(layer_state);

    // ─── _WIN: Klein bottle + status ────────────────────────
    if (layer == _WIN) {
        // Clear top region (rows 0-31)
        for (uint8_t row = 0; row < 32; row++) {
            for (uint8_t col = 0; col < 32; col++) {
                oled_write_pixel(col, row, false);
            }
        }
        draw_klein(0);
        klein_tick();
        draw_status_line(layer);
#ifdef WPM_ENABLE
        char wpm_buf[6];
        snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
        oled_set_cursor(0, 12);
        oled_write(wpm_buf, false);
#endif
        return false;
    }

    // ─── _GAME: Helix ring + status ─────────────────────────
    if (layer == _GAME) {
        // Clear top region (rows 0-31)
        for (uint8_t row = 0; row < 32; row++) {
            for (uint8_t col = 0; col < 32; col++) {
                oled_write_pixel(col, row, false);
            }
        }
        draw_helix(0);
        helix_tick();
        draw_status_line(layer);
#ifdef WPM_ENABLE
        char wpm_buf[6];
        snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
        oled_set_cursor(0, 12);
        oled_write(wpm_buf, false);
#endif
        return false;
    }

    // ─── _BASE: Tesseract + status + WPM tier indicator ─────
    if (layer == _BASE) {
        // Clear region (rows 0-31)
        for (uint8_t row = 0; row < 32; row++) {
            for (uint8_t col = 0; col < 32; col++) {
                oled_write_pixel(col, row, false);
            }
        }
        tess_draw(0);
        tess_tick();

        // Status line in middle
        draw_status_line(layer);

#ifdef WPM_ENABLE
        // WPM number at row 12
        char wpm_buf[6];
        snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
        oled_set_cursor(0, 12);
        oled_write(wpm_buf, false);
#endif
        // Animated bracketed WPM tier at bottom
        // Clear bottom pixel region
        for (uint8_t row = 104; row < 128; row++) {
            for (uint8_t col = 0; col < 32; col++) {
                oled_write_pixel(col, row, false);
            }
        }
        draw_wpm_tier();
        return false;
    }

    // ─── _NUM: Möbius strip + status ────────────────────────
    if (layer == _NUM) {
        // Clear top region (rows 0-31)
        for (uint8_t row = 0; row < 32; row++) {
            for (uint8_t col = 0; col < 32; col++) {
                oled_write_pixel(col, row, false);
            }
        }
        draw_mobius(0);
        mobius_tick();
        draw_status_line(layer);
#ifdef WPM_ENABLE
        char wpm_buf[6];
        snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
        oled_set_cursor(0, 12);
        oled_write(wpm_buf, false);
#endif
        return false;
    }

    // ─── _CFG: Matrix rain with digits + status ─────────────
    if (layer == _CFG) {
        mtrx_draw();
        draw_status_line(layer);
#ifdef WPM_ENABLE
        char wpm_buf[6];
        snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
        oled_set_cursor(0, 12);
        oled_write(wpm_buf, false);
#endif
        return false;
    }

    // ─── _NAV: Torus + status ───────────────────────────────
    if (layer == _NAV) {
        // Clear region (rows 0-31)
        for (uint8_t row = 0; row < 32; row++) {
            for (uint8_t col = 0; col < 32; col++) {
                oled_write_pixel(col, row, false);
            }
        }
        draw_torus(0);
        torus_tick();
        draw_status_line(layer);
#ifdef WPM_ENABLE
        char wpm_buf[6];
        snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
        oled_set_cursor(0, 12);
        oled_write(wpm_buf, false);
#endif
        return false;
    }

    // ─── _SYM: Pulsating sphere + status ────────────────────
    if (layer == _SYM) {
        // Clear top region (rows 0-31)
        for (uint8_t row = 0; row < 32; row++) {
            for (uint8_t col = 0; col < 32; col++) {
                oled_write_pixel(col, row, false);
            }
        }
        draw_sphere(0);
        sphere_tick();
        draw_status_line(layer);
#ifdef WPM_ENABLE
        char wpm_buf[6];
        snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
        oled_set_cursor(0, 12);
        oled_write(wpm_buf, false);
#endif
        return false;
    }

    // ─── _NUMPAD: Hopf fibration + status ────────────────────
    if (layer == _NUMPAD) {
        // Clear top region (rows 0-31)
        for (uint8_t row = 0; row < 32; row++) {
            for (uint8_t col = 0; col < 32; col++) {
                oled_write_pixel(col, row, false);
            }
        }
        draw_hopf(0);
        hopf_tick();
        draw_status_line(layer);
#ifdef WPM_ENABLE
        char wpm_buf[6];
        snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
        oled_set_cursor(0, 12);
        oled_write(wpm_buf, false);
#endif
        return false;
    }

    // ─── _CAT, fallback: status-only display ─────────────────
    // No animation — just the layer name (large, inverted),
    // mods, and WPM. Used for CAT lockout state.
    oled_set_cursor(0, 1);
    switch (layer) {
        case _CAT:    oled_write_P(PSTR(" CAT "), true);  break;
        default:      oled_write_P(PSTR(" ?   "), false); break;
    }
    oled_set_cursor(0, 3);
    oled_write_P(PSTR("LAYER"), false);

    // Mods at row 6
    uint8_t mods = get_mods() | get_oneshot_mods();
    oled_set_cursor(0, 6);
    oled_write_P(PSTR("C"), (mods & MOD_MASK_CTRL)  ? true : false);
    oled_write_P(PSTR("A"), (mods & MOD_MASK_ALT)   ? true : false);
    oled_write_P(PSTR("S"), (mods & MOD_MASK_SHIFT) ? true : false);
    oled_write_P(PSTR("G"), (mods & MOD_MASK_GUI)   ? true : false);

    // Locks at row 8
    led_t leds = host_keyboard_led_state();
    oled_set_cursor(0, 8);
    oled_write_P(PSTR("CAPS "), leds.caps_lock);
    oled_set_cursor(0, 9);
    oled_write_P(PSTR("NUM  "), leds.num_lock);

#ifdef WPM_ENABLE
    char wpm_buf[6];
    snprintf(wpm_buf, sizeof(wpm_buf), "%3uw", get_current_wpm());
    oled_set_cursor(0, 12);
    oled_write(wpm_buf, false);
#endif
    return false;
}
#endif

void keyboard_post_init_user(void) {
    rgb_matrix_enable_noeeprom();
    rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
    rgb_matrix_sethsv_noeeprom(0,255,200);
    rgb_matrix_set_speed_noeeprom(30);
}
