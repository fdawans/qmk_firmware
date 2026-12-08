#include QMK_KEYBOARD_H
// Host layout is Belgian AZERTY (Windows) -> BE_* keycodes
#include "keymap_belgian.h"
// SEND_STRING types for a Belgian AZERTY host (defines the lookup table once, for the whole firmware)
#include "sendstring_belgian.h"
#include "fd_keycodes.h"
#include "keycount.h"

// Layers
#define _BASE 0
#define _SYM 1
#define _NAV 2

// Thumb keys: tap = key, hold = layer or modifier
#define SYM_SPC LT(_SYM, KC_SPC)   // left thumb: Space / SYM
#define NAV_BSPC LT(_NAV, KC_BSPC) // right thumb: Backspace / NAV
#define CTL_TAB LCTL_T(KC_TAB)     // left thumb: Tab / Ctrl

// System and app shortcuts
#define TASKM LCTL(LSFT(KC_ESC)) // Task Manager
#define SNIP LGUI(LSFT(BE_S)) // Snipping Tool
#define WINV LGUI(BE_V) // Clipboard history (Win+V)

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

// Mouse jiggler: human-like moves, see jiggler.c. Any other key press switches it off.
#include "jiggler.h"

void jg_mouse(int8_t dx, int8_t dy, int8_t wheel) {
    report_mouse_t r = {0};
    r.x = dx;
    r.y = dy;
    r.v = wheel;
    host_mouse_send(&r);
}

void jg_quiet_key(void) {
    tap_code(KC_F15); // no default action on Windows, keeps the session "active"
}

void jg_minimize_all(void) {
    tap_code16(LGUI(BE_M));
}

void jg_restore_all(void) {
    tap_code16(LGUI(LSFT(BE_M)));
}

void jg_click(void) {
    report_mouse_t r = {0};
    r.buttons = MOUSE_BTN1;
    host_mouse_send(&r);
    r.buttons = 0;
    host_mouse_send(&r);
}

static void update_led(layer_state_t state); // defined below

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Usage statistics: count presses per key and layer (no order kept, see keycount.c)
    if (record->event.pressed) {
        keycount_record(get_highest_layer(layer_state), record->event.key.row, record->event.key.col);
    }

    // Touching any other key while the jiggler runs gives control back to you
    if (record->event.pressed && keycode != JIGGLER && jiggler_is_on()) {
        jiggler_stop();
        update_led(layer_state);
    }

    switch (keycode) {
        case BTICK: // backtick: the Belgian ` is a dead key, so send it followed by a space
            if (record->event.pressed) {
                tap_code16(BE_GRV);
                tap_code(KC_SPC);
            }
            return false;

        case CNT_DUMP: // type the key counts (open an empty Notepad first)
            if (record->event.pressed) {
                keycount_dump();
            }
            return false;

        case KB_TEST: // layout self-test: types a known line; open Notepad and compare
            if (record->event.pressed) {
                // If Windows uses the Belgian AZERTY layout, the output is exactly:
                // @#$%&*()_+-=[]{}|\;:'",.<>/? 0123456789 AZaz
                SEND_STRING("@#$%&*()_+-=[]{}|\\;:'\",.<>/? 0123456789 AZaz\n");
            }
            return false;

        case CNT_RESET:
            if (record->event.pressed) {
                keycount_reset();
            }
            return false;

        case CLR_KB: // release everything (fix stuck keys)
            if (record->event.pressed) {
                clear_keyboard();
            }
            return false;

        case JIGGLER:
            if (record->event.pressed) {
                jiggler_toggle(timer_read32());
                update_led(layer_state); // show/hide the purple jiggler colour right away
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
  // Letters: Colemak-DH (QWFPB JLUY' / ARSTG MNEIO / ZXCDV KH,.-), sent as Belgian AZERTY codes. Digits on the number row. Thumbs left: Space (hold SYM), Secret 1, Secret 2, with Tab (hold Ctrl) and Del above the two secrets | right: Esc, Enter, Backspace (hold NAV), Secrets 3-4 above Esc, Enter. Centre keys: Play/Pause, Next (top), ( ) (home; also on SYM). Outer left: Snip, Win+V, Alt, Shift, mouse jiggler | right: Vol+, Vol-, = (next to O), Shift, Task Manager. ' at the top-right pinky; , . - right of H. Bottom row: ! + e-grave | e-acute / ?
     SNIP     ,BE_1     ,BE_2     ,BE_3     ,BE_4     ,BE_5     ,                BE_6     ,BE_7     ,BE_8     ,BE_9     ,BE_0     ,KC_VOLU ,
     WINV     ,BE_Q     ,BE_W     ,BE_F     ,BE_P     ,BE_B     ,KC_MPLY  ,                KC_MNXT  ,BE_J     ,BE_L     ,BE_U     ,BE_Y     ,BE_QUOT  ,KC_VOLD ,
     KC_LALT  ,BE_A     ,BE_R     ,BE_S     ,BE_T     ,BE_G     ,BE_LPRN  ,                BE_RPRN  ,BE_M     ,BE_N     ,BE_E     ,BE_I     ,BE_O     ,BE_EQL  ,
     KC_LSFT  ,BE_Z     ,BE_X     ,BE_C     ,BE_D     ,BE_V     ,CTL_TAB  ,KC_DEL  ,                SECRET3  ,SECRET4  ,BE_K     ,BE_H     ,BE_COMM  ,BE_DOT   ,BE_MINS  ,KC_RSFT ,
     JIGGLER  ,BE_EXLM  ,BE_PLUS  ,BE_EGRV  ,SYM_SPC  ,SECRET1  ,SECRET2  ,                KC_ESC   ,KC_ENT  ,NAV_BSPC ,BE_EACU  ,BE_SLSH  ,BE_QUES  ,TASKM 
  ),
[_SYM] = LAYOUT(
  // Hold LEFT thumb (left bottom row stays empty: that thumb holds the layer). F1-F10 on the number row; ( ) under F4/F5, [ ] under F6/F7, { } under = &, < > under a-grave +. Home rows: a-grave + $ = & | " - _ * %. Mnemonics (Colemak letters): $ on S, u-grave on U, # on H, a-grave on A, c-cedilla on C; @ on Q, backtick on W, EUR on F, dead diaeresis on Y, dead ^ on K. Right bottom: # ; : | over H , . -, backslash over /
     _______  ,KC_F1    ,KC_F2    ,KC_F3    ,KC_F4    ,KC_F5    ,                KC_F6    ,KC_F7    ,KC_F8    ,KC_F9    ,KC_F10   ,_______ ,
     _______  ,AT       ,BTICK    ,EURO     ,BE_LPRN  ,BE_RPRN  ,XXXXXXX  ,                XXXXXXX  ,LBRC     ,RBRC     ,BE_UGRV  ,BE_DIAE  ,XXXXXXX  ,_______ ,
     _______  ,BE_AGRV  ,BE_PLUS  ,BE_DLR   ,BE_EQL   ,BE_AMPR  ,XXXXXXX  ,                XXXXXXX  ,BE_DQUO  ,BE_MINS  ,BE_UNDS  ,BE_ASTR  ,BE_PERC  ,_______ ,
     _______  ,LESSTN   ,MORETN   ,BE_CCED  ,LCBR     ,RCBR     ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,DCIR     ,BE_HASH  ,BE_SCLN  ,BE_COLN  ,PIPE     ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______  ,_______  ,XXXXXXX  ,                _______  ,_______  ,_______  ,XXXXXXX  ,BSLS     ,XXXXXXX  ,XXXXXXX 
  ),
[_NAV] = LAYOUT(
  // Hold RIGHT thumb. Number row = Win+1..0 (taskbar apps), Under Win+1: type key counts; under Win+3: layout test; reset counts on the bottom-left corner (out of the way). Clear stuck keys under Win+5. Left home: Ctrl, Alt, Shift, Win to hold with arrows. Right: arrows (inverted T), Home/End beside Up, PgUp/PgDn on the pinky column, Del and Backspace (auto-repeat). Use normal Ctrl+Z/X/C/V on BASE
     _______  ,LGUI(KC_1) ,LGUI(KC_2) ,LGUI(KC_3) ,LGUI(KC_4) ,LGUI(KC_5) ,                LGUI(KC_6) ,LGUI(KC_7) ,LGUI(KC_8) ,LGUI(KC_9) ,LGUI(KC_0) ,_______ ,
     _______  ,CNT_DUMP ,XXXXXXX  ,KB_TEST  ,XXXXXXX  ,CLR_KB   ,XXXXXXX  ,                XXXXXXX  ,KC_DEL   ,KC_HOME  ,KC_UP    ,KC_END   ,KC_PGUP  ,_______ ,
     _______  ,XXXXXXX  ,KC_LCTL  ,KC_LALT  ,KC_LSFT  ,KC_LGUI  ,XXXXXXX  ,                XXXXXXX  ,KC_BSPC  ,KC_LEFT  ,KC_DOWN  ,KC_RIGHT ,KC_PGDN  ,_______ ,
     _______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,                XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______ ,
     CNT_RESET ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,_______  ,_______  ,XXXXXXX  ,                _______  ,_______  ,_______  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX  ,XXXXXXX 
  ),
};

// Permissive hold for the layer keys only. For Tab/Ctrl it is off, so a fast "Tab then letter"
// (e.g. moving between Excel cells and typing) stays Tab + letter instead of Ctrl+letter.
// To get Ctrl, hold Tab a moment (TAPPING_TERM) before pressing the letter.
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return keycode != CTL_TAB;
}

// Underglow: purple = mouse jiggler on, green = SYM, red = NAV, off = BASE.
// White for 1.5 s at start-up: quick check that the LEDs work.
#define BOOT_FLASH_MS 1500
static bool     boot_flash = true;
static uint16_t boot_timer;

// `state` is the NEW layer state (inside layer_state_set_user, the global layer_state is still the old one)
static void update_led(layer_state_t state) {
    if (boot_flash) return;
    if (jiggler_is_on()) {
        rgblight_enable_noeeprom();
        rgblight_sethsv_noeeprom(HSV_PURPLE);
    } else {
        switch (get_highest_layer(state)) {
            case _NAV:
                rgblight_enable_noeeprom();
                rgblight_sethsv_noeeprom(HSV_RED);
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

layer_state_t layer_state_set_user(layer_state_t state) {
    update_led(state); // layer colour
    return state;
}

void keyboard_post_init_user(void) {
    keycount_init();
    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT); // no animation, in case the saved mode was one
    rgblight_sethsv_noeeprom(HSV_WHITE);
    boot_timer = timer_read();
}

void matrix_scan_user(void) {
    if (boot_flash && timer_elapsed(boot_timer) > BOOT_FLASH_MS) {
        boot_flash = false;
        update_led(layer_state);
    }
    jiggler_task(timer_read32());
    keycount_task();
}
