#include QMK_KEYBOARD_H
//for keymap
#include "keymap_belgian.h"
//for macros using Belgian keymap
#include "sendstring_belgian.h"
//for keylogging
#include "debug.h"
// for mac
#include "keymap_french_osx.h"

// Layers
#define _COL 0
#define _CAPS 1
#define _SYM 2
#define _NAV 3
#define _FN 4

//Used for _SYM Layer (Lock Numbers) & _FN Layer (Lock Function Keys)
//#define TAPPING_TOGGLE 1

//Activate Layer on Hold, Press Space on Tap //Backspace: KC_BSPC
#define NAV_SPC LT(_NAV, KC_SPC)
#define FN_DEL LT(_FN, KC_DEL)
#define SYM_BSPC LT(_SYM, KC_BSPC)

//Mod-tap
#define CMD_ENT RGUI_T(KC_ENTER) // Win/Cmd on Hold, Enter on Tap
#define CTL_TB RCTL_T(KC_TAB) // Ctrl on Hold, Tab on Tap
//#define ALT_SHR RALT_T(KC_ENTER) // Alt/Option on Hold, Shortcat App on Tap complex keycode, see tapdance
//#define ALT_FLOW ALT_T(KC_PAST) //Alt on Hold, Numpad * on Tap (FLOW)

// Launcher
// #define LAUNCH KC_PAST //Numpad * on Tap/Hold (FLOW)
#define LAUNCH LGUI(KC_SPC)

//Shortcuts on NAV Layer or on Double Tap
// Mac // Windows (replace CTRL by CMD)
#define _SEL LGUI(KC_Q) // LCTL(KC_Q) // Ctrl + A in AZERTY
#define _REDO LGUI(LSFT(KC_W)) // LCTL(KC_Y) // CMD+Shift+Z or Ctrl + Y
#define _UNDO LGUI(KC_W) // LCTL(KC_W) //Ctrl + Z in AZERTY or CMD+Z
#define _COPY LGUI(KC_C) // LCTL(KC_C)
#define _CUT LGUI(KC_X) // LCTL(KC_X)
#define _PASTE LGUI(KC_V) // LCTL(KC_V)

//One Shot Layers / Sticky Keys
//Press to switch layer for the next key
//Hold to keep layer on
//#define M_SYM OSL(_SYM)
//#define M_FN OSL(_FN)

//Switch to layer and stay on it until key is press again
#define LK_CAPS TG(_CAPS)
#define LK_SYM TG(_SYM)

//One Shot Modifiers / Sticky Keys
//Press to apply modifier for the next key
//Hold to keep modifier on
/* Unused
#define M_SFT OSM(MOD_LSFT)
#define M_CTR OSM(MOD_LCTL)
#define M_ALT OSM(MOD_LALT)
*/

// Own programs
// #define DITTO KC_PSLS // Numpad '/' to start Ditto
// #define CHEAT KC_INS // Insert to start Cheat (unused)
// SHORT (Shortcat)
//#define SHORT LALT(KC_SPC)

//Change Virtual Desktops
#define DESK_R LCTL(LWIN(KC_RIGHT))
#define DESK_L LCTL(LWIN(KC_LEFT))

// Go to last app - (Alt + Tab)
// Windows // Mac
#define LAST_APP LGUI(KC_TAB) // LCTL(KC_TAB)
// Go to last app & loop - (Alt + Shift + Tab)
#define LOOP_APP LCTR(LSFT(KC_TAB))

// Go to Switch Windows // Via Raycast: CMD + @
#define SWITCH LGUI(FR_LABK)

// Replacement for ALT/CMD+TAB
#define CMD1 LGUI(KC_1)
#define CMD2 LGUI(KC_2)
#define CMD3 LGUI(KC_3)
#define CMD4 LGUI(KC_4)
#define CMD5 LGUI(KC_5)

// Quit App
// Mac (CMD + Q) // Windows (Alt + F4)
#define QUIT LGUI(KC_A) // CMD + Q quit app // LALT(KC_F4)

// Ctrl + Home / Ctrl + End
#define CTR_HOME LCTL(KC_HOME)
#define CTR_END LCTL(KC_END)

//Task Manager & Snipping Tool (Screenshot)
#define TASKM LCTL(LSFT(KC_ESC))
#define SNIP LGUI(LSFT(KC_5)) // LWIN(LSFT(KC_S))

// Shift + Tab
#define SH_TAB LSFT(KC_TAB)

// Alt + Tab (macro not working)
// #define ALTTAB LGUI(KC_TAB)

// Volume Up & Volume Down
// Brightness Up & Brightness Down
// Mac // Windows
#define VOLUP KC__VOLUP // KC_VOLU
#define VOLDN KC__VOLDOWN // KC_VOLD
#define BRIUP KC_BRMU // KC_BRIU
#define BRIDN KC_BRMD // KC_BRID

// Mac layout keys for AZERTY FR (different than Win AZERTY BE)
// Mac // Windows
#define AT FR_LABK // BE_AT @
#define HASH FR_RABK // BE_HASH #
#define LESSTN FR_AT  // BE_LABK <
#define MORETN FR_HASH // BE_RABK >
#define BSLS FR_BSLS // BE_BSLS -- back slash
#define PIPE FR_PIPE // BE_PIPE |
#define EURO FR_EURO // BE_EURO
#define LBRC FR_LBRC // BE_LBRC -- left bracket
#define RBRC FR_RBRC // BE_RBRC
#define LCBR FR_LCBR // BE_LCBR -- left curly bracket
#define RCBR FR_RCBR // BE_RCBR

// Mac Window Management
#define WMAX LCTL(LALT(KC_UP))
#define WFULL LCTL(LALT(KC_DOWN))
#define WLEFT LCTL(LALT(KC_LEFT))
#define WRIGHT LCTL(LALT(KC_RIGHT))
#define WDLEFT LGUI(LCTL(LALT(KC_LEFT)))
#define WDRIGHT LGUI(LCTL(LALT(KC_LEFT)))

// Mac & Windows Tab Management (Safari/Firefox, VSCode)
#define TBLEFT LGUI(LALT(KC_LEFT)) // LCTL(KC_PGDN) // goes left (previous)
#define TBRIGHT LGUI(LALT(KC_RIGHT)) // LCTL(KC_PGUP) // goes right (next)
#define TBQUIT LGUI(KC_Z) // LCTL(KC_Z) // Ctrl + W in AZERTY or CMD + W

/*
// Keymouse Normal Mode Alt + [ (replaced by Win Vind)
// NOT WORKING - issue with EN/BE keycodes
#define MOUSEN LALT(KC_RBRC)
// Keymouse Fast Mode Alt + ]
#define MOUSEF LALT(KC_LBRC)

VSCode AceJump (Vimium for VSCode)
#define A_LINE LALT(KC_E) // Alt + E for going to line popup
#define A_MULTI LALT(KC_SCLN) // Alt + M for jumping to multiple keys popup
#define A_SELEC LALT(KC_S) // Alt + S for selecting until key popup
#define A_JUMP LALT(KC_J) // Alt + J for jumping to key popup

// Win Vind (Vimium for Windows UI)
#define W_LEFT LCTL(LALT(KC_Z)) // Ctrl + Alt + BE_W for left mouse click
#define W_RIGHT LCTL(LALT(KC_X)) // Ctrl + Alt + BE_X for right mouse click
*/

//Delay on Windows Key
//#define M_WIN OSM(MOD_LGUI)

// Keylogger
#if KEYLOGGER_ENABLE
# ifdef AUTOLOG_ENABLE
bool log_enable = true;
# else
bool log_enable = false;
# endif
#endif

// Mouse Jiggler On/Off
#define jiggle_delay 10000
bool mouse_jiggle_mode = false;
static bool is_toggled = false;
uint32_t jiggle_timer = 0;

// Variables for Alt + Tab in single key
#define alt_tab_delay 1000
bool is_alt_tab_active = false;
uint16_t alt_tab_timer = 0;

// Tap Dance keycodes - Use TD(code) in layout to use
enum td_keycodes {
    QUOT,
    CLR,
    SH_M,
    SHRT,
    //EXIT,
    //AGRV
    };

// Custom keycodes - only for macros
enum custom_keycodes {
    USER = SAFE_RANGE,
    MAILP,
    MAILB,
    ETREM,
    UCIRC,
    ECIRC,
    OCIRC,
    PASS,
    PHONE,
    LOGIN,
    //MINI,
    VS_FOCUS,
    ALT_TAB,
    JIGGLER,
    SQLEXEC,
    SECRET1,
    SECRET2
};

__attribute__ ((weak))
bool process_record_secrets(uint16_t keycode, keyrecord_t *record) {
  return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {

// Keylogger to export to hid_listen (open hid_listen.exe to log keys)
#if KEYLOGGER_ENABLE
  if (log_enable) {
    uint8_t layer = biton32(layer_state);

    if (layer == _COL) {
      uprintf (
        "KL: col=%02d, row=%02d, pressed=%d, layer=%s\n",
        record->event.key.col,
        record->event.key.row,
        record->event.pressed,
        "_COL");

    } else if (layer == _CAPS) {
      uprintf(
        "KL: col=%02d, row=%02d, pressed=%d, layer=%s\n",
        record->event.key.row,
        record->event.key.col,
        record->event.pressed,
        "_CAPS"
      );
    } else if (layer == _SYM) {
      uprintf(
        "KL: col=%02d, row=%02d, pressed=%d, layer=%s\n",
        record->event.key.row,
        record->event.key.col,
        record->event.pressed,
        "_SYM"
      );
    } else if (layer == _NAV) {
      uprintf(
        "KL: col=%02d, row=%02d, pressed=%d, layer=%s\n",
        record->event.key.row,
        record->event.key.col,
        record->event.pressed,
        "_NAV"
      );
      //else then is FN layer (last/5th layer)
    } else {
      uprintf(
        "KL: col=%02d, row=%02d, pressed=%d, layer=%s\n",
        record->event.key.row,
        record->event.key.col,
        record->event.pressed,
        "_FN"
      );
    }
    }
#endif

    switch (keycode) {
    case USER:
    // User name
        if (record->event.pressed) {
            SEND_STRING("u548868");
        } else {
        }
        break;
    case MAILP:
    // Personal email
    // Press alt then key 2 on qwerty then release alt to get @ on azerty BE
        if (record->event.pressed) {
            SEND_STRING("info"SS_DOWN(X_RALT)SS_TAP(X_2)SS_UP(X_RALT)"floriandawans.com");
        } else {
        }
        break;
    case MAILB:
    // Business email
        if (record->event.pressed) {
            SEND_STRING("florian.dawans"SS_DOWN(X_RALT)SS_TAP(X_2)SS_UP(X_RALT)"bpost.be");
        } else {
        }
        break;
    case PASS:
        if (record->event.pressed) {
            SEND_STRING("Bpost05"SS_TAP(X_ENTER));
        } else {
        }
        break;
    case LOGIN:
    // Windows auto login
        if (record->event.pressed) {
            SEND_STRING("u548868"SS_TAP(X_TAB)"Bpost05"SS_TAP(X_ENTER));
        } else {
        }
        break;
    case PHONE:
    // Phone number
        if (record->event.pressed) {
            SEND_STRING("0494781375");
        } else {
        }
        break;
    case ETREM:
    // ë on a single key
        if (record->event.pressed) {
            register_mods(MOD_BIT(KC_LSFT));
            register_code(BE_DCIR);
            unregister_mods(MOD_BIT(KC_LSFT));
            unregister_code(BE_DCIR);
            register_code(BE_E);
            unregister_code(BE_E);
        } else {
        }
        break;
    case UCIRC:
    // û on a single key
        if (record->event.pressed) {
            register_code(BE_DCIR);
            unregister_code(BE_DCIR);
            register_code(BE_U);
            unregister_code(BE_U);
        } else {
        }
        break;

    case ECIRC:
    // ê on a single key
        if (record->event.pressed) {
            register_code(BE_DCIR);
            unregister_code(BE_DCIR);
            register_code(BE_E);
            unregister_code(BE_E);
        } else {
        }
        break;

    case OCIRC:
    // ô on a single key
        if (record->event.pressed) {
            register_code(BE_DCIR);
            unregister_code(BE_DCIR);
            register_code(BE_O);
            unregister_code(BE_O);
        } else {
        }
        break;

    case VS_FOCUS:
    // Switch to 1st or 2nd side window in VSCode Editor - Ctrl + K then Ctrl + PgDown
        if (record->event.pressed) {
                SEND_STRING(SS_RCTL("k") SS_TAP(X_DOWN));
        } else {
        }
        break;

    case ALT_TAB:
    // Single key alt + tab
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
      break;

    case JIGGLER:
    // Move mouse every minute
      if (record->event.pressed) {
          is_toggled ^=1;
          if (is_toggled) { // if key is toggled
        mouse_jiggle_mode = true; // activate jiggle mode
        jiggle_timer = timer_read32(); // reset timer
      } else {
        mouse_jiggle_mode = false;
            }
      }
      break;
    case SQLEXEC:
    // VSCode: Auto connect and execute SQL file to acceptance database, Ctrl + T, Enter, Ctrl + E
        if (record->event.pressed) {
            register_mods(MOD_BIT(KC_LCTRL));
            register_code(BE_T);
            register_code(KC_ENTER);
            unregister_mods(MOD_BIT(KC_LCTRL));
            unregister_code(BE_T);
            unregister_code(KC_ENTER);
            _delay_ms(2000);
            register_mods(MOD_BIT(KC_LCTRL));
            register_code(BE_E);
            unregister_mods(MOD_BIT(KC_LCTRL));
            unregister_code(BE_E);
        } else {
        }
        break;

        /*case MINI: //Minimize current app (Alt + Space + N)
        if (record->event.pressed) {
            register_mods(MOD_BIT(KC_LALT));
            register_code(KC_SPC);
            unregister_mods(MOD_BIT(KC_LALT));
            unregister_code(KC_SPC);
            register_code(BE_N);
            unregister_code(BE_N);
        } else {
        }
        break;
    */
}
  return process_record_secrets(keycode, record);
};



// Define a type containing as many tapdance states as you need
typedef enum {
    SINGLE_TAP,
    SINGLE_HOLD,
    DOUBLE_SINGLE_TAP
} td_state_t;

// Create a global instance of the tapdance state type
static td_state_t td_state;

// Declare your tapdance functions:

// Function to determine the current tapdance state
uint8_t cur_dance(qk_tap_dance_state_t *state);

// `finished` and `reset` functions for each tapdance keycode
//void exit_finished(qk_tap_dance_state_t *state, void *user_data);
//void exit_reset(qk_tap_dance_state_t *state, void *user_data);
void quot_finished(qk_tap_dance_state_t *state, void *user_data);
void quot_reset(qk_tap_dance_state_t *state, void *user_data);
void clear_finished(qk_tap_dance_state_t *state, void *user_data);
void clear_reset(qk_tap_dance_state_t *state, void *user_data);
void shiftm_finished(qk_tap_dance_state_t *state, void *user_data);
void shiftm_reset(qk_tap_dance_state_t *state, void *user_data);
void shrt_finished(qk_tap_dance_state_t *state, void *user_data);
void shrt_reset(qk_tap_dance_state_t *state, void *user_data);

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[_COL] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     TD(CLR) ,_______ ,_______ ,TD(QUOT),_______ ,BE_UNDS ,                                            BE_MINS ,_______ ,BE_SLSH ,_______ ,_______ ,CMD1    ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     KC_F1   ,BE_Q    ,BE_W    ,BE_F    ,BE_P    ,BE_B    ,BE_PLUS ,                          BE_EQL  ,BE_J    ,BE_L    ,BE_U    ,BE_Y    ,BE_EGRV ,CMD2    ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     SWITCH  ,BE_A    ,BE_R    ,BE_S    ,BE_T    ,BE_G    ,BE_LPRN ,                          BE_RPRN ,TD(SH_M),BE_N    ,BE_E    ,BE_I    ,BE_O    ,CMD3    ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     XXXXXXX ,BE_Z    ,BE_X    ,BE_C    ,BE_D    ,BE_V    ,LK_CAPS ,VS_FOCUS,        SNIP    ,LK_SYM  ,BE_K    ,BE_H    ,BE_COMM ,BE_DOT  ,BE_EACU ,CMD4    ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     QUIT    ,_______ ,_______ ,LAUNCH  ,     NAV_SPC     ,CMD_ENT ,TD(SHRT),        CTL_TB  ,FN_DEL  ,    SYM_BSPC     ,BE_QUES ,_SEL    ,_COPY   ,CMD5
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
     [_CAPS] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______ ,_______ ,_______ ,_______ ,_______ ,_______ ,                                            _______ ,_______ ,_______ ,_______ ,_______ ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,S(BE_Q) ,S(BE_W) ,S(BE_F) ,S(BE_P) ,S(BE_B) ,_______ ,                          _______ ,S(BE_J) ,S(BE_L) ,S(BE_U) ,S(BE_Y) ,BE_EGRV ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,S(BE_A) ,S(BE_R) ,S(BE_S) ,S(BE_T) ,S(BE_G) ,BE_LPRN ,                          BE_RPRN ,S(BE_M) ,S(BE_N) ,S(BE_E) ,S(BE_I) ,S(BE_O) ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,S(BE_Z) ,S(BE_X) ,S(BE_C) ,S(BE_D) ,S(BE_V) ,_______ ,_______,         _______ ,_______ ,S(BE_K) ,S(BE_H) ,BE_COMM ,BE_DOT  ,BE_EACU ,_______ ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     _______ ,_______ ,_______ ,_______ ,     _______     , _______ ,_______ ,        _______ ,_______ ,    _______     ,_______ ,_______ ,_______ ,_______
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
   [_SYM] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______ ,_______ ,_______ ,BE_SLSH ,_______ ,_______                                             ,_______ ,_______ ,BSLS    ,_______ ,_______ ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,BE_AMP  ,BE_7    ,BE_8    ,BE_9    ,BE_MINS ,_______ ,                          _______ ,AT      ,HASH    ,BE_UGRV ,UCIRC   ,ETREM   ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,BE_AGRV ,BE_4    ,BE_5    ,BE_6    ,BE_PLUS ,LBRC    ,                          RBRC    ,BE_DLR  ,BE_CCED ,EURO    ,BE_EXLM ,OCIRC   ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,BE_ASTR ,BE_1    ,BE_2    ,BE_3    ,BE_PERC ,_______ ,_______ ,        _______ ,_______ ,LESSTN  ,MORETN  ,BE_SCLN ,BE_COLN ,ECIRC   ,_______ ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     _______ ,BE_COMM ,BE_DOT  ,BE_0    ,     _______     ,_______ ,_______ ,        _______ ,_______ ,    _______      ,PIPE    ,_______ ,_______ ,_______
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
     [_NAV] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______ ,_______ ,_______ ,_______ ,_______ ,XXXXXXX                                             ,XXXXXXX ,XXXXXXX ,XXXXXXX ,XXXXXXX ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,XXXXXXX ,LAST_APP,KC_RGUI ,KC_ESC  ,_SEL    ,_______ ,                          XXXXXXX ,KC_PGUP ,KC_HOME ,KC_UP   ,KC_END  ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,ALT_TAB ,KC_TAB  ,KC_LSFT ,KC_LALT ,KC_LCTRL,LCBR    ,                          RCBR    ,KC_PGDN ,KC_LEFT ,KC_DOWN ,KC_RIGHT,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,_UNDO   ,_REDO   ,_CUT    ,_COPY   ,_PASTE  ,_______ ,_______ ,        _______ ,_______ ,XXXXXXX ,TBLEFT  ,TBQUIT  ,TBRIGHT ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     _______ ,XXXXXXX ,XXXXXXX ,XXXXXXX ,     _______     ,_______ ,_______ ,        _______ ,_______ ,    _______      ,_______ ,_______ ,XXXXXXX ,_______
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
     [_FN] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______ ,XXXXXXX ,XXXXXXX ,XXXXXXX ,XXXXXXX ,XXXXXXX ,                                            XXXXXXX ,SECRET1 ,SECRET2 ,XXXXXXX ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     VOLUP   ,RGB_TOG ,XXXXXXX ,WMAX    ,XXXXXXX ,XXXXXXX ,XXXXXXX ,                          XXXXXXX ,XXXXXXX ,SQLEXEC ,USER    ,JIGGLER ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     VOLDN   ,KC_ASRP ,WLEFT   ,WFULL   ,WRIGHT  ,XXXXXXX ,LCBR    ,                          RCBR    ,TASKM   ,MAILB   ,PASS    ,MAILP   ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     BRIUP   ,KC_ASUP ,WDLEFT  ,XXXXXXX ,WDRIGHT ,XXXXXXX ,_______ ,_______ ,        _______ ,_______ ,DESK_L  ,DESK_R  ,LOGIN   ,PHONE   ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     BRIDN   ,KC_ASDN ,XXXXXXX ,XXXXXXX ,     _______     ,_______ ,_______ ,        _______ ,_______ ,    _______      ,XXXXXXX ,XXXXXXX ,_______ ,_______
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
};

// Determine the tapdance state to return
uint8_t cur_dance(qk_tap_dance_state_t *state) {
    if (state->count == 1) {
        if (state->interrupted || !state->pressed) return SINGLE_TAP;
        else return SINGLE_HOLD;
    }

    if (state->count == 2) return DOUBLE_SINGLE_TAP;
    else return 3; // Any number higher than the maximum state value you return above
}

// Handle the possible states for each tapdance keycode you define:

void exit_finished(qk_tap_dance_state_t *state, void *user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
        case SINGLE_TAP: // Ctrl + W (Close Tab)
            register_mods(MOD_BIT(KC_LCTRL));
            register_code16(BE_W);
            break;
        case SINGLE_HOLD: // Alt + F4 (Close Program)
            register_mods(MOD_BIT(KC_LALT));
            register_code16(KC_F4);
            break;
        case DOUBLE_SINGLE_TAP:
            register_mods(MOD_BIT(KC_LCTRL));
            register_code16(BE_W);
            register_mods(MOD_BIT(KC_LCTRL));
            register_code16(BE_W);
    }
}

void exit_reset(qk_tap_dance_state_t *state, void *user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
        case SINGLE_TAP: // Ctrl + W (Close Tab)
            unregister_mods(MOD_BIT(KC_LCTRL));
            unregister_code16(BE_W);
            break;
        case SINGLE_HOLD: // Alt + F4 (Close Program)
            unregister_mods(MOD_BIT(KC_LALT));
            unregister_code16(KC_F4);
            break;
        case DOUBLE_SINGLE_TAP:
            unregister_mods(MOD_BIT(KC_LCTRL));
            unregister_code16(BE_W);
            unregister_mods(MOD_BIT(KC_LCTRL));
            unregister_code16(BE_W);
    }
}


void quot_finished(qk_tap_dance_state_t *state, void *user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
        case SINGLE_TAP: // KC_4 = ' on Windows BE
            //register_code16(KC_4);
            register_code16(BE_QUOT);
            break;
        case SINGLE_HOLD:
            break;
        case DOUBLE_SINGLE_TAP: // KC_3 = " on Windows BE
            //register_code16(KC_3);
            register_code16(BE_DQUO);
    }
}


void quot_reset(qk_tap_dance_state_t *state, void *user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
        case SINGLE_TAP: // KC_4 = ' on Windows BE
            //register_code16(KC_4);
            unregister_code16(BE_QUOT);
            break;
        case SINGLE_HOLD:
            break;
        case DOUBLE_SINGLE_TAP: // KC_3 = " on Windows BE
            //register_code16(KC_3);
            unregister_code16(BE_DQUO);
    }
}

void clear_finished(qk_tap_dance_state_t *state, void *user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
        case SINGLE_TAP:
            //register_code16(KC_ESC);
            clear_keyboard();
            break;
        case SINGLE_HOLD:
            clear_keyboard();
            break;
        case DOUBLE_SINGLE_TAP:
            //unregister_code16(KC_ESC);
            clear_keyboard();
    }
}

void clear_reset(qk_tap_dance_state_t *state, void *user_data) {
    switch (td_state) {
        case SINGLE_TAP:
            //unregister_code16(KC_ESC);
            clear_keyboard();
            break;
        case SINGLE_HOLD:
            clear_keyboard();
            break;
        case DOUBLE_SINGLE_TAP:
            //unregister_code16(KC_ESC);
            clear_keyboard();
    }
}

void shiftm_finished(qk_tap_dance_state_t *state, void *user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
        case SINGLE_TAP: // m
            register_code16(BE_M);
            break;
        case SINGLE_HOLD: // M
            register_mods(MOD_BIT(KC_LSFT));
            register_code16(BE_M);
            break;
        case DOUBLE_SINGLE_TAP: // mm
            register_code16(BE_M);
            register_code16(BE_M);
    }
}

void shiftm_reset(qk_tap_dance_state_t *state, void *user_data) {
    switch (td_state) {
        case SINGLE_TAP:
            unregister_code16(BE_M);
            break;
        case SINGLE_HOLD:
            unregister_mods(MOD_BIT(KC_LSFT));
            unregister_code16(BE_M);
            break;
        case DOUBLE_SINGLE_TAP:
            unregister_code16(BE_M);
            unregister_code16(BE_M);
    }
}

void shrt_finished(qk_tap_dance_state_t *state, void *user_data) {
    switch (td_state) {
        case SINGLE_TAP: // m
            register_mods(MOD_BIT(KC_LALT));
            register_code16(KC_SPC);
            break;
        case SINGLE_HOLD: // M
            register_mods(MOD_BIT(KC_LALT));
            break;
        case DOUBLE_SINGLE_TAP:
            register_mods(MOD_BIT(KC_LALT));
            register_code16(KC_SPC);
    }
}

void shrt_reset(qk_tap_dance_state_t *state, void *user_data) {
    switch (td_state) {
        case SINGLE_TAP:
            unregister_mods(MOD_BIT(KC_LALT));
            unregister_code16(KC_SPC);
            break;
        case SINGLE_HOLD:
            unregister_mods(MOD_BIT(KC_LALT));
            break;
        case DOUBLE_SINGLE_TAP:
            unregister_mods(MOD_BIT(KC_LALT));
            unregister_code16(KC_SPC);
    }
}

/*
void agrv_finished(qk_tap_dance_state_t *state, void *user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
        case SINGLE_TAP:
            register_code16(BE_A);
            break;
        case SINGLE_HOLD: // A
            register_mods(MOD_BIT(KC_LSFT));
            register_code16(BE_A);
            break;
        case DOUBLE_SINGLE_TAP: // à
            register_code16(BE_AGRV);
    }
}

void agrv_reset(qk_tap_dance_state_t *state, void *user_data) {
 td_state = cur_dance(state);
    switch (td_state) {
        case SINGLE_TAP:
            unregister_code16(BE_A);
            break;
        case SINGLE_HOLD:
            unregister_mods(MOD_BIT(KC_LSFT));
            unregister_code16(BE_A);
            break;
        case DOUBLE_SINGLE_TAP:
            unregister_code16(BE_AGRV);
    }
}
*/

// Define `ACTION_TAP_DANCE_FN_ADVANCED()` for each tapdance keycode, passing in `finished` and `reset` functions
qk_tap_dance_action_t tap_dance_actions[] = {
    [QUOT] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, quot_finished, quot_reset),
    [CLR] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, clear_finished, clear_reset),
    [SH_M] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, shiftm_finished, shiftm_reset),
    [SHRT] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, shrt_finished, shrt_reset)
    //,[EXIT] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, exit_finished, exit_reset)
    //,[AGRV] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, agrv_finished, agrv_reset)
};

// Common LED indicator
void update_led(void) {
    // If Jiggle Mode is activated
  if (mouse_jiggle_mode) {
        rgblight_enable_noeeprom();
        rgblight_sethsv_noeeprom(HSV_PURPLE);
  } else {
    // If Capslock is activated
    if (host_keyboard_leds() & (1<<USB_LED_CAPS_LOCK)) {
            rgblight_enable_noeeprom();
            rgblight_sethsv_noeeprom(HSV_WHITE);
    } else {
        // Check layer and show color
        switch (biton32(layer_state)) {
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
        case _CAPS:
            rgblight_enable_noeeprom();
            rgblight_sethsv_noeeprom(HSV_WHITE);
            break;
        case _COL:
            default:
                rgblight_disable_noeeprom();
                break;
    }
  }
}
}

void led_set_user(uint8_t usb_led) {
  // must be trigger to
  // - activate capslock color
  // - go back to the proper layer color if needed when quitting capslock
  update_led();
}

uint32_t layer_state_set_user(uint32_t state) {
  // must be trigger to
  // - activate a layer color
  // - de-activate a layer color
  update_led();
  return state;
}

void matrix_scan_user(void) {
      if (is_alt_tab_active) {
    if (timer_elapsed(alt_tab_timer) > alt_tab_delay) {
      unregister_code(KC_LALT);
      is_alt_tab_active = false;
    }
  }
    if (mouse_jiggle_mode) { // if jiggle mode on
        if (timer_elapsed32(jiggle_timer) > jiggle_delay) {// if timer > delay
        tap_code(KC_MS_UP); // Send mouse movements
        tap_code(KC_MS_DOWN);
        tap_code(KC_MS_LEFT);
        tap_code(KC_MS_RIGHT);
        tap_code(KC_MS_WH_UP);
        tap_code(KC_MS_WH_DOWN);
        jiggle_timer = timer_read32();  // Reset timer
  }
 }
}

