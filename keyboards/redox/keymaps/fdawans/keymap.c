#include QMK_KEYBOARD_H
// Host layout is Belgian AZERTY (Windows) -> BE_* keycodes
#include "keymap_belgian.h"
#include "fd_keycodes.h"

// Layers
#define _BASE 0
#define _SYM 1
#define _NAV 2
#define _FN 3

// Layer keys (thumbs): tap = key, hold = layer
#define SYM_SPC LT(_SYM, KC_SPC)   // left thumb: Space / SYM
#define FN_DEL LT(_FN, KC_DEL)     // left thumb: Delete / FN
#define NAV_BSPC LT(_NAV, KC_BSPC) // right thumb: Backspace / NAV

// System and app shortcuts
#define TASKM LCTL(LSFT(KC_ESC)) // Task Manager
#define DESK_L LGUI(LCTL(KC_LEFT)) // Virtual desktop left
#define DESK_R LGUI(LCTL(KC_RIGHT)) // Virtual desktop right
#define TASKV LGUI(KC_TAB) // Task view
#define SHOWD LGUI(BE_D) // Show desktop
#define SNIP LGUI(LSFT(BE_S)) // Snipping Tool
#define WINV LGUI(BE_V) // Clipboard history (Win+V)
#define FIND LCTL(BE_F) // Find
#define REPL LCTL(BE_H) // Replace
#define RUNQ LCTL(KC_ENT) // Run query (BigQuery) / confirm (Excel)
#define CMNT LCTL(KC_DOT) // Toggle line comment: Ctrl + the ":" key (AZERTY equivalent of Ctrl+/). Test in BigQuery
#define FILLD LCTL(BE_D) // Fill down (Excel)
#define FLTR LCTL(LSFT(BE_L)) // Toggle filter (Excel)
#define SAVE LCTL(BE_S) // Save

//Shortcuts on NAV Layer
#define SEL LCTL(BE_A) // Select all
#define REDO LCTL(BE_Y) // Redo
#define UNDO LCTL(BE_Z) // Undo
#define COPY LCTL(BE_C) // Copy
#define CUT LCTL(BE_X) // Cut
#define PASTE LCTL(BE_V) // Paste
#define SH_TAB LSFT(KC_TAB) // Shift + Tab (remove tab)
#define SH_ENT LSFT(KC_ENTER) // Shift + Enter (new line)
// Tab Management (browser, VSCode)
#define LEFTTAB LCTL(KC_PGUP) // Previous tab
#define RIGHTTAB LCTL(KC_PGDN) // Next tab
#define QUITTAB LCTL(BE_W) // Close tab

// Symbol aliases (Belgian AZERTY)
#define AT BE_AT // @
#define LESSTN BE_LABK // <
#define MORETN BE_RABK // >
#define DCIR BE_DCIR // dead ^ : then a vowel gives ê û ô î â
#define BSLS BE_BSLS // backslash
#define PIPE BE_PIPE // |
#define EURO BE_EURO
#define LBRC BE_LBRC // [
#define RBRC BE_RBRC // ]
#define LCBR BE_LCBR // {
#define RCBR BE_RCBR // }

// Mouse Jiggler On/Off
#define JIGGLE_DELAY 10000 // 10 seconds
static bool mouse_jiggle_mode = false;
static uint32_t jiggle_timer = 0;

// Single-key Alt/Cmd + Tab
#define ALT_TAB_DELAY 600
static bool is_alt_tab_active = false;
static uint16_t alt_tab_timer = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef KEYLOGGER_ENABLE
    // Export to hid_listen (build with KEYLOGGER_ENABLE=yes)
    uprintf("KL: col=%02d, row=%02d, pressed=%d, layer=%d\n",
            record->event.key.col, record->event.key.row,
            record->event.pressed, get_highest_layer(layer_state));
#endif

    switch (keycode) {
        case CLR_KB: // release everything (fix stuck keys)
            if (record->event.pressed) {
                clear_keyboard();
            }
            return false;

        case ALT_TAB: // Alt + Tab on Windows
            if (record->event.pressed) {
                if (!is_alt_tab_active) {
                    is_alt_tab_active = true;
                    register_code(KC_LALT);
                }
                alt_tab_timer = timer_read();
                register_code(KC_TAB);
            } else {
                unregister_code(KC_TAB);
            }
            return false;

        case JIGGLER:
            if (record->event.pressed) {
                mouse_jiggle_mode = !mouse_jiggle_mode;
                if (mouse_jiggle_mode) {
                    jiggle_timer = timer_read32();
                }
            }
            return false;
    }
    // SECRET1..4 are handled in secrets.c (if present)
    return process_record_secrets(keycode, record);
}

// Overridden by secrets.c when that file exists
__attribute__((weak)) bool process_record_secrets(uint16_t keycode, keyrecord_t *record) {
    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[_BASE] = LAYOUT(
  // Digits on the number row. Thumbs left: Space (hold SYM), Tab, Del (hold FN) | right: Esc, Enter, Backspace (hold NAV). Bottom row: Win+V ! e-grave | e-acute /. Prime row: , . ' ?. Outer: Snip (top-left), Alt/Ctrl/Shift left | Save, Alt, Ctrl, Shift right Above thumbs: Find above Tab, Replace above Del | Comment (Ctrl+/) above Esc, Run (Ctrl+Enter) above Enter.
     SNIP     ,BE_1     ,BE_2     ,BE_3     ,BE_4     ,BE_5     ,                BE_6     ,BE_7     ,BE_8     ,BE_9     ,BE_0     ,SAVE    ,
     KC_LALT  ,BE_A     ,BE_Z     ,BE_E     ,BE_R     ,BE_T     ,_______  ,                _______  ,BE_Y     ,BE_U     ,BE_I     ,BE_O     ,BE_P     ,KC_LALT ,
     KC_LCTL  ,BE_Q     ,BE_S     ,BE_D     ,BE_F     ,BE_G     ,BE_LPRN  ,                BE_RPRN  ,BE_H     ,BE_J     ,BE_K     ,BE_L     ,BE_M     ,KC_RCTL ,
     KC_LSFT  ,BE_W     ,BE_X     ,BE_C     ,BE_V     ,BE_B     ,FIND     ,REPL     ,                CMNT     ,RUNQ     ,BE_N     ,BE_COMM  ,BE_DOT   ,BE_QUOT  ,BE_QUES  ,KC_RSFT ,
     WINV     ,_______  ,BE_EXLM  ,BE_EGRV  ,SYM_SPC  ,KC_TAB   ,FN_DEL   ,                KC_ESC   ,KC_ENT   ,NAV_BSPC ,BE_EACU  ,BE_SLSH  ,_______  ,_______ 
  ),
[_SYM] = LAYOUT(
  // Hold LEFT thumb (so no keys on the left bottom row). F1-F10 on the number row; { } under F4/F5, [ ] under F8/F9, < > under = &. @ A, a-grave Q, $ S, + D, = F, & G, # H, - J, _ K, * L, % M; EUR E, u-grave U, c-cedilla C, dead ^ Z, dead diaeresis X
     _______  ,KC_F1    ,KC_F2    ,KC_F3    ,KC_F4    ,KC_F5    ,                KC_F6    ,KC_F7    ,KC_F8    ,KC_F9    ,KC_F10   ,_______ ,
     _______  ,AT       ,DCIR     ,EURO     ,LCBR     ,RCBR     ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,BE_UGRV  ,LBRC     ,RBRC     ,XXXXXXX  ,_______ ,
     _______  ,BE_AGRV  ,BE_DLR   ,BE_PLUS  ,BE_EQL   ,BE_AMPR  ,XXXXXXX  ,                XXXXXXX  ,BE_HASH  ,BE_MINS  ,BE_UNDS  ,BE_ASTR  ,BE_PERC  ,_______ ,
     _______  ,XXXXXXX  ,BE_DIAE  ,BE_CCED  ,LESSTN   ,MORETN   ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,BE_SCLN  ,BE_COLN  ,BE_DQUO  ,PIPE     ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______  ,_______  ,XXXXXXX  ,                _______  ,_______  ,_______  ,XXXXXXX  ,BSLS     ,XXXXXXX  ,XXXXXXX 
  ),
[_NAV] = LAYOUT(
  // Hold RIGHT thumb. Number row = Win+1..0. Left: mods, edit keys. Right: arrows (inverted T), Home/End beside Up, PgUp/PgDn on the pinky column, Del and Backspace on the index column (auto-repeat works here)
     _______  ,LGUI(KC_1) ,LGUI(KC_2) ,LGUI(KC_3) ,LGUI(KC_4) ,LGUI(KC_5) ,                LGUI(KC_6) ,LGUI(KC_7) ,LGUI(KC_8) ,LGUI(KC_9) ,LGUI(KC_0) ,_______ ,
     _______  ,SH_ENT   ,SH_TAB   ,XXXXXXX  ,XXXXXXX  ,SEL      ,XXXXXXX  ,                XXXXXXX  ,KC_DEL   ,KC_HOME  ,KC_UP    ,KC_END   ,KC_PGUP  ,_______ ,
     _______  ,ALT_TAB  ,KC_LCTL  ,KC_LALT  ,KC_LSFT  ,KC_LGUI  ,XXXXXXX  ,                XXXXXXX  ,KC_BSPC  ,KC_LEFT  ,KC_DOWN  ,KC_RIGHT ,KC_PGDN  ,_______ ,
     _______  ,UNDO     ,CUT      ,COPY     ,PASTE    ,REDO     ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,LEFTTAB  ,QUITTAB  ,RIGHTTAB ,XXXXXXX  ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______  ,_______  ,XXXXXXX  ,                _______  ,_______  ,_______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX 
  ),
[_FN] = LAYOUT(
  // Hold the Del thumb (left). Left home: Fill down D. Right: Filter L, Mute, Vol-/Vol+ on J/K, Prev/Play/Next on the row below. Top: secrets (left), desktops (right), F11/F12, clear keys
     XXXXXXX  ,SECRET1  ,SECRET2  ,SECRET3  ,SECRET4  ,CLR_KB   ,                DESK_L   ,DESK_R   ,TASKV    ,SHOWD    ,TASKM    ,JIGGLER ,
     XXXXXXX  ,KC_F11   ,KC_F12   ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX ,
     XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,FILLD    ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                KC_MUTE  ,XXXXXXX  ,KC_VOLD  ,KC_VOLU  ,FLTR     ,XXXXXXX  ,XXXXXXX ,
     XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,KC_MPRV  ,KC_MPLY  ,KC_MNXT  ,XXXXXXX  ,XXXXXXX ,
     XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______  ,_______  ,_______  ,                _______  ,_______  ,_______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX 
  ),
};

// Common LED indicator
static void update_led(void) {
    if (mouse_jiggle_mode) {
        rgblight_enable_noeeprom();
        rgblight_sethsv_noeeprom(HSV_PURPLE);
    } else if (host_keyboard_led_state().caps_lock) {
        rgblight_enable_noeeprom();
        rgblight_sethsv_noeeprom(HSV_WHITE);
    } else {
        switch (get_highest_layer(layer_state)) {
            case _NAV:
                rgblight_enable_noeeprom();
                rgblight_sethsv_noeeprom(HSV_RED);
                break;
            case _FN:
                rgblight_enable_noeeprom();
                rgblight_sethsv_noeeprom(HSV_BLUE);
                break;
            case _SYM:
                rgblight_enable_noeeprom();
                rgblight_sethsv_noeeprom(HSV_GREEN);
                break;
            default:
                rgblight_disable_noeeprom();
                break;
        }
    }
}

bool led_update_user(led_t led_state) {
    update_led(); // caps lock colour / back to layer colour
    return true;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    update_led(); // layer colour
    return state;
}

void matrix_scan_user(void) {
    if (is_alt_tab_active && timer_elapsed(alt_tab_timer) > ALT_TAB_DELAY) {
        unregister_code(KC_LALT);
        is_alt_tab_active = false;
    }
    if (mouse_jiggle_mode && timer_elapsed32(jiggle_timer) > JIGGLE_DELAY) {
        tap_code(MS_UP);
        tap_code(MS_DOWN);
        tap_code(MS_LEFT);
        tap_code(MS_RGHT);
        tap_code(MS_WHLU);
        tap_code(MS_WHLD);
        jiggle_timer = timer_read32();
    }
}
