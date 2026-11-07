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
#define CTL_TAB LCTL_T(KC_TAB)     // left thumb: Tab / Ctrl

// System and app shortcuts
#define TASKM LCTL(LSFT(KC_ESC)) // Task Manager
#define DESK_L LGUI(LCTL(KC_LEFT)) // Virtual desktop left
#define DESK_R LGUI(LCTL(KC_RIGHT)) // Virtual desktop right
#define TASKV LGUI(KC_TAB) // Task view
#define SHOWD LGUI(BE_D) // Show desktop
#define SNIP LGUI(LSFT(BE_S)) // Snipping Tool
#define WINV LGUI(BE_V) // Clipboard history (Win+V)
#define CMNT LCTL(KC_DOT) // Toggle line comment: Ctrl + the ":" key (AZERTY equivalent of Ctrl+/). Test in BigQuery

// Tab Management (browser, VSCode)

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

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef KEYLOGGER_ENABLE
    // Export to hid_listen (build with KEYLOGGER_ENABLE=yes)
    uprintf("KL: col=%02d, row=%02d, pressed=%d, layer=%d\n",
            record->event.key.col, record->event.key.row,
            record->event.pressed, get_highest_layer(layer_state));
#endif

    switch (keycode) {
        case BTICK: // backtick: the Belgian ` is a dead key, so send it followed by a space
            if (record->event.pressed) {
                tap_code16(BE_GRV);
                tap_code(KC_SPC);
            }
            return false;

        case CLR_KB: // release everything (fix stuck keys)
            if (record->event.pressed) {
                clear_keyboard();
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
  // Digits on the number row. Thumbs left: Space (hold SYM), Tab (hold Ctrl), Del (hold FN) | right: Esc, Enter, Backspace (hold NAV). Outer left: Snip, -, Alt (home row: Alt+Tab = Alt + Tab thumb), Shift, Win+V | right: ? (next to M), Shift. Above Esc: Comment. Prime row: , . ' -  Bottom row: ! e-grave | e-acute /
     SNIP     ,BE_1     ,BE_2     ,BE_3     ,BE_4     ,BE_5     ,                BE_6     ,BE_7     ,BE_8     ,BE_9     ,BE_0     ,_______ ,
     _______  ,BE_A     ,BE_Z     ,BE_E     ,BE_R     ,BE_T     ,_______  ,                _______  ,BE_Y     ,BE_U     ,BE_I     ,BE_O     ,BE_P     ,_______ ,
     KC_LALT  ,BE_Q     ,BE_S     ,BE_D     ,BE_F     ,BE_G     ,BE_LPRN  ,                BE_RPRN  ,BE_H     ,BE_J     ,BE_K     ,BE_L     ,BE_M     ,BE_QUES ,
     KC_LSFT  ,BE_W     ,BE_X     ,BE_C     ,BE_V     ,BE_B     ,_______  ,_______  ,                CMNT     ,_______  ,BE_N     ,BE_COMM  ,BE_DOT   ,BE_QUOT  ,BE_MINS  ,KC_RSFT ,
     WINV     ,_______  ,BE_EXLM  ,BE_EGRV  ,SYM_SPC  ,CTL_TAB  ,FN_DEL   ,                KC_ESC   ,KC_ENT   ,NAV_BSPC ,BE_EACU  ,BE_SLSH  ,_______  ,_______ 
  ),
[_SYM] = LAYOUT(
  // Hold LEFT thumb (so no keys on the left bottom row). F1-F10 on the number row; { } under F4/F5, [ ] under F8/F9, < > under = &. @ A, a-grave Q, $ S, + D, = F, & G, " H, - J, _ K, * L, % M; EUR E, u-grave U, c-cedilla C, dead diaeresis under F6, dead ^ under ", backtick under F2
     _______  ,KC_F1    ,KC_F2    ,KC_F3    ,KC_F4    ,KC_F5    ,                KC_F6    ,KC_F7    ,KC_F8    ,KC_F9    ,KC_F10   ,_______ ,
     _______  ,AT       ,BTICK    ,EURO     ,LCBR     ,RCBR     ,XXXXXXX  ,                XXXXXXX  ,BE_DIAE  ,BE_UGRV  ,LBRC     ,RBRC     ,XXXXXXX  ,_______ ,
     _______  ,BE_AGRV  ,BE_DLR   ,BE_PLUS  ,BE_EQL   ,BE_AMPR  ,XXXXXXX  ,                XXXXXXX  ,BE_DQUO  ,BE_MINS  ,BE_UNDS  ,BE_ASTR  ,BE_PERC  ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,BE_CCED  ,LESSTN   ,MORETN   ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,DCIR     ,BE_SCLN  ,BE_COLN  ,BE_HASH  ,PIPE     ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______  ,_______  ,XXXXXXX  ,                _______  ,_______  ,_______  ,XXXXXXX  ,BSLS     ,XXXXXXX  ,XXXXXXX 
  ),
[_NAV] = LAYOUT(
  // Hold RIGHT thumb. Number row = Win+1..0 (taskbar apps). Left home: Ctrl, Alt, Shift, Win to hold with arrows. Right: arrows (inverted T), Home/End beside Up, PgUp/PgDn on the pinky column, Del and Backspace (auto-repeat). Use normal Ctrl+Z/X/C/V on BASE
     _______  ,LGUI(KC_1) ,LGUI(KC_2) ,LGUI(KC_3) ,LGUI(KC_4) ,LGUI(KC_5) ,                LGUI(KC_6) ,LGUI(KC_7) ,LGUI(KC_8) ,LGUI(KC_9) ,LGUI(KC_0) ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,KC_DEL   ,KC_HOME  ,KC_UP    ,KC_END   ,KC_PGUP  ,_______ ,
     _______  ,XXXXXXX  ,KC_LCTL  ,KC_LALT  ,KC_LSFT  ,KC_LGUI  ,XXXXXXX  ,                XXXXXXX  ,KC_BSPC  ,KC_LEFT  ,KC_DOWN  ,KC_RIGHT ,KC_PGDN  ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______  ,_______  ,XXXXXXX  ,                _______  ,_______  ,_______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX 
  ),
[_FN] = LAYOUT(
  // Hold the Del thumb (left). Right: Mute, Vol-/Vol+ on J/K, Prev/Play/Next on the row below. Top: secrets (left), desktops (right), F11/F12, clear keys
     XXXXXXX  ,SECRET1  ,SECRET2  ,SECRET3  ,SECRET4  ,CLR_KB   ,                DESK_L   ,DESK_R   ,TASKV    ,SHOWD    ,TASKM    ,JIGGLER ,
     XXXXXXX  ,KC_F11   ,KC_F12   ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX ,
     XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                KC_MUTE  ,XXXXXXX  ,KC_VOLD  ,KC_VOLU  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX ,
     XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,KC_MPRV  ,KC_MPLY  ,KC_MNXT  ,XXXXXXX  ,XXXXXXX ,
     XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______  ,_______  ,_______  ,                _______  ,_______  ,_______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX 
  ),
};

// Permissive hold for the layer keys only. For Tab/Ctrl it is off, so a fast "Tab then letter"
// (e.g. moving between Excel cells and typing) stays Tab + letter instead of Ctrl+letter.
// To get Ctrl, hold Tab a moment (TAPPING_TERM) before pressing the letter.
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return keycode != CTL_TAB;
}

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
