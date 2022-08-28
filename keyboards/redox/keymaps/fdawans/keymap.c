#include QMK_KEYBOARD_H
//for keymap
#include "keymap_belgian.h"
//for macros using Belgian keymap
#include "sendstring_belgian.h"
//for keylogging
#include "debug.h"
// for mac
#include "keymap_french_mac_iso.h"

// Layers
#define _COL 0
#define _CAPS 1
#define _SYM 2
#define _NAV 3
#define _FN 4

// Home row mods - MacOS most used: Ctrl < Option < Command < Shift
// Old) Shift - Alt - Cmd 
// Current) Alt - Shift - Cmd for chording Shift+Cmd and Shift+Alt 

// Activate Layer on Hold, Press Space on Tap //Backspace: KC_BSPC
#define NAV_SPC LT(_NAV, KC_SPC)
#define FN_DEL LT(_FN, KC_DEL)
#define SYM_BSPC LT(_SYM, KC_BSPC)

// Lock layers
#define LK_CAPS TG(_CAPS)
#define LK_SYM TG(_SYM)

// Mod-tap (Mod with simple key only)
#define CMD_ENT RGUI_T(KC_ENTER) // Win/Cmd on Hold, Enter on Tap
#define CTL_TB RCTL_T(KC_TAB) // Ctrl on Hold, Tab on Tap

// One Shot Key (no need to hold)
#define ALT OSM(MOD_LALT)

// App Shortcuts
#define LAUNCH LGUI(KC_SPC) //  KC_PAST //Numpad * on Tap/Hold (FLOW) // Launcher (Raycast on Mac, Flow on PC)
#define SHORT LALT(KC_SPC) // Shortcat: OPTION+SPACE
#define VSCODE LALT(KC_V) // VSCode
#define OUTLOOK LALT(KC_O) // Outlook
#define SLACK LALT(KC_S) // Slack
#define EXCEL LALT(KC_E) // Excel
#define TASKM LCTL(LSFT(KC_ESC)) // Task Manager Windows -- to update
#define SNIP LGUI(LSFT(KC_5)) // LWIN(LSFT(KC_S)) // Snipping Tool (Screenshot)
#define SAFARI LALT(KC_I) // Safari
#define ONENOTE LALT(KC_N) // Onenote
#define QCKNOTE LALT(KC_M) // Floating Note
#define FINDER LALT(KC_P) // Finder
#define SEARCH LALT(KC_F) // Search Files
#define GOOGLE LALT(KC_G) // Search Google
#define CLIPBD LALT(KC_C) // Clipboard
#define SPOTIFY LALT(KC_K) // Spotify
#define GOTOBAR LGUI(KC_K) // CommandPalette (changed) + Slack bar (default) + Safari bar (changed)
#define VS_SIDE LGUI(KC_COMM) // sidebar (show/hide) - remapped to CMD + ; // Also slack show/hide right bar - CMD + DOT (;)
#define SAVE LGUI(KC_S)

// VSCode Shortcuts
#define VS_FRMT LALT(LSFT(KC_F)) // Format Document - SHIFT+OPTION+F
#define VS_RUN LCTL(LALT(KC_R)) // Run dbt model - CTRL+OPTION+R
#define VS_SHNK LCTL(LSFT(KC_LEFT)) // Shrink
#define VS_EXPD LCTL(LSFT(KC_RIGHT)) // Expand
#define VS_EXP LGUI(LSFT(KC_E)) // explore 
#define VS_GIT LCTL(LSFT(KC_G)) // git 
#define VS_SRCH LGUI(LSFT(KC_F)) // search
#define VS_TERM LCTL(KC_NUHS) // terminal (CMD + ;)
#define VS_PROB LGUI(LSFT(KC_P)) // problems - CTRL+SHIFT+P
#define VS_COMBK LALT(LSFT(KC_B)) // Toggle comment Block - SHIFT+OPTION+B
#define VS_COMLN LALT(LSFT(KC_L)) // Toggle Line comment - SHIFT+OPTION+L
#define VS_SPLIT LGUI(LALT(LCTL(KC_S))) // Split Editor : CTRL SHIFT OPTION CMD + : Move between editors - Use move to right/left tab on NAV layer
#define VS_FILE LGUI(KC_P) // Go to file
#define VS_ALL LGUI(KC_L) // Multi-cursor: Select all occurrences
#define VS_NEXT LGUI(KC_D) // Multi-cursor: Select next occurrence
#define VS_SKIP LGUI(KC_H) // Multi-cursor: Skip next occurrence (changed in VSCode)
#define VS_UNDO LGUI(KC_U) // Multi-cursor: Undo last occurrence
#define VS_LINE LCTL(KC_G) // Go to line

//Shortcuts on NAV Layer
#define SEL LGUI(KC_Q) // LCTL(KC_Q) // Ctrl + A in AZERTY
#define REDO LGUI(LSFT(KC_W)) // LCTL(KC_Y) // CMD+Shift+Z or Ctrl + Y
#define UNDO LGUI(KC_W) // LCTL(KC_W) //Ctrl + Z in AZERTY or CMD+Z
#define COPY LGUI(KC_C) // LCTL(KC_C)
#define CUT LGUI(KC_X) // LCTL(KC_X)
#define PASTE LGUI(KC_V) // LCTL(KC_V)
#define PASTEX LGUI(LALT(LSFT(KC_V))) // Paste text only - for Mac
#define SH_TAB LSFT(KC_TAB) // Shift + Tab (remove tab)
#define SH_ENT LSFT(KC_ENTER) // Shift + Enter (new line)
#define LASTAPP LGUI(KC_TAB) // LCTL(KC_TAB) // Go to last app (or Window)
#define QUITAPP LGUI(KC_A) // CMD + Q quit app // LALT(KC_F4)
// Mac & Windows Tab Management (Safari/Firefox, VSCode)
#define LEFTTAB LGUI(LALT(KC_LEFT)) // LCTL(KC_PGDN) // goes left (previous)
#define RIGHTTAB LGUI(LALT(KC_RIGHT)) // LCTL(KC_PGUP) // goes right (next)
#define QUITTAB LGUI(KC_Z) // LCTL(KC_Z) // Ctrl + W in AZERTY or CMD + W

// Loop Windows of the same app (Mac only) 
// Not useful with ALTTAB software - shows App Windows separately
// #define LOOP_WIN LGUI(KC_GRV) // CMD + @

// Replacement for ALT/CMD+TAB - Choose Tab within Window
#define CMD1 LGUI(KC_1) // Tab 1
#define CMD2 LGUI(KC_2) // Tab 2
#define CMD3 LGUI(KC_3) // etc...
#define CMD4 LGUI(KC_4)
#define CMD5 LGUI(KC_5)

// Mac Window Management
#define WMAX LCTL(LALT(KC_UP)) // Window full screen
#define WFULL LCTL(LALT(KC_DOWN)) // Window mid screen
#define WLEFT LCTL(LALT(KC_LEFT)) // Window on left half
#define WRIGHT LCTL(LALT(KC_RIGHT)) // Window on right half
#define WDLEFT LGUI(LCTL(LALT(KC_LEFT))) // Move app to next scrren
// #define WDRIGHT LGUI(LCTL(LALT(KC_LEFT)))

// Media Functions
#define VOLUP KC__VOLUP // KC_VOLU (Win) // Volume Up
#define VOLDN KC__VOLDOWN // KC_VOLD (Win) // Volume Dn
#define BRIUP KC_BRMU // KC_BRIU (Win) // Brightness Up
#define BRIDN KC_BRMD // KC_BRID (Win) // Brightness Dn

// Mac layout keys for AZERTY FR (different than Win AZERTY BE)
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

/*
VSCode AceJump (Vimium for VSCode)
#define A_LINE LALT(KC_E) // Alt + E for going to line popup
#define A_MULTI LALT(KC_SCLN) // Alt + M for jumping to multiple keys popup
#define A_SELEC LALT(KC_S) // Alt + S for selecting until key popup
#define A_JUMP LALT(KC_J) // Alt + J for jumping to key popup

// Change Virtual Desktops
#define DESK_R LCTL(LWIN(KC_RIGHT))
#define DESK_L LCTL(LWIN(KC_LEFT))
*/

// Keylogger
#if KEYLOGGER_ENABLE
# ifdef AUTOLOG_ENABLE
bool log_enable = true;
# else
bool log_enable = false;
# endif
#endif

// Mouse Jiggler On/Off
#define jiggle_delay 10000 // 10 seconds
bool mouse_jiggle_mode = false;
static bool is_toggled = false;
uint32_t jiggle_timer = 0;

// Variables for Alt + Tab in single key
#define alt_tab_delay 600
bool is_alt_tab_active = false;
uint16_t alt_tab_timer = 0;

// Tap Dance keycodes - Use TD(code) in layout to use
enum td_keycodes {
    CLR,
    SH_M
    };

// Custom keycodes - only for macros
enum custom_keycodes {
    USER = SAFE_RANGE,
    ETREM,
    UCIRC,
    ECIRC,
    OCIRC,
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

    case ALT_TAB:
    // Single key alt + tab 
    // KC_LALT on Windows / KC_LGUI on Mac
      if (record->event.pressed) {
        if (!is_alt_tab_active) {
          is_alt_tab_active = true;
          register_code(KC_LGUI);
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
void clear_finished(qk_tap_dance_state_t *state, void *user_data);
void clear_reset(qk_tap_dance_state_t *state, void *user_data);
void shiftm_finished(qk_tap_dance_state_t *state, void *user_data);
void shiftm_reset(qk_tap_dance_state_t *state, void *user_data);

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[_COL] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     TD(CLR) ,BE_1    ,BE_2    ,BE_3    ,BE_4    ,BE_5    ,                                            BE_6    ,BE_7    ,BE_8    ,BE_9    ,BE_0    ,SAVE    ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     SLACK   ,BE_Q    ,BE_W    ,BE_F    ,BE_P    ,BE_B    ,LCBR    ,                          RCBR    ,BE_J    ,BE_L    ,BE_U    ,BE_Y    ,BE_EGRV ,OUTLOOK ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     SHORT   ,BE_A    ,BE_R    ,BE_S    ,BE_T    ,BE_G    ,FINDER  ,                          GOOGLE  ,TD(SH_M),BE_N    ,BE_E    ,BE_I    ,BE_O    ,VSCODE  ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     SAFARI  ,BE_Z    ,BE_X    ,BE_C    ,BE_D    ,BE_V    ,LK_CAPS ,QCKNOTE ,        SNIP    ,LK_SYM  ,BE_K    ,BE_H    ,BE_COMM ,BE_DOT  ,BE_EACU ,EXCEL   ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     ONENOTE ,_______ ,_______ ,LAUNCH  ,     NAV_SPC     ,CMD_ENT ,ALT     ,        CTL_TB  ,FN_DEL  ,    SYM_BSPC     ,BE_QUES ,_______ ,_______ ,SPOTIFY
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
     [_CAPS] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______ ,_______ ,_______ ,_______ ,_______ ,_______ ,                                            _______ ,_______ ,_______ ,_______ ,_______ ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,S(BE_Q) ,S(BE_W) ,S(BE_F) ,S(BE_P) ,S(BE_B) ,_______ ,                          _______ ,S(BE_J) ,S(BE_L) ,S(BE_U) ,S(BE_Y) ,BE_EGRV ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,S(BE_A) ,S(BE_R) ,S(BE_S) ,S(BE_T) ,S(BE_G) ,_______ ,                          _______ ,S(BE_M) ,S(BE_N) ,S(BE_E) ,S(BE_I) ,S(BE_O) ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,S(BE_Z) ,S(BE_X) ,S(BE_C) ,S(BE_D) ,S(BE_V) ,_______ ,_______,         _______ ,_______ ,S(BE_K) ,S(BE_H) ,BE_COMM ,BE_DOT  ,BE_EACU ,_______ ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     _______ ,_______ ,_______ ,_______ ,     _______     ,_______ ,_______ ,        _______ ,_______ ,    _______      ,_______ ,_______ ,_______ ,_______
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
   [_SYM] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______ ,CMD1    ,CMD2    ,CMD3    ,CMD4    ,CMD5                                                ,_______ ,_______ ,_______ ,_______ ,_______ ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,BE_AMPR ,BE_DQUO ,BE_QUOT ,BE_SLSH ,FR_LSQU ,LBRC    ,                          RBRC    ,AT      ,HASH    ,BE_UGRV ,UCIRC   ,ETREM   ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,BE_AGRV ,BE_MINS ,BE_EQL  ,BE_UNDS ,BE_PLUS ,SEARCH  ,                          CLIPBD  ,BE_DLR  ,BE_CCED ,EURO    ,BE_EXLM ,OCIRC   ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,BE_ASTR ,BSLS    ,BE_LPRN ,BE_RPRN ,BE_PERC ,_______ ,_______ ,        _______ ,_______ ,LESSTN  ,MORETN  ,BE_SCLN ,BE_COLN ,ECIRC   ,_______ ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     _______ ,_______ ,_______ ,_______ ,     _______     ,_______ ,_______ ,        _______ ,_______ ,    _______      ,PIPE    ,BSLS    ,_______ ,_______
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
     [_NAV] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______ ,_______ ,_______ ,_______ ,_______ ,XXXXXXX                                             ,XXXXXXX ,XXXXXXX ,XXXXXXX ,XXXXXXX ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,SH_ENT  ,SH_TAB  ,KC_RGUI ,KC_ESC  ,SEL     ,LBRC ,                             LBRC    ,KC_PGUP ,XXXXXXX ,KC_UP   ,XXXXXXX ,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,ALT_TAB ,KC_TAB  ,KC_LALT ,KC_LSFT ,KC_LGUI ,SEARCH  ,                          CLIPBD  ,KC_PGDN ,KC_LEFT ,KC_DOWN ,KC_RIGHT,LASTAPP,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     _______ ,UNDO    ,REDO    ,CUT     ,COPY    ,PASTE   ,_______ ,_______ ,        _______ ,_______ ,XXXXXXX ,LEFTTAB ,QUITTAB ,RIGHTTAB,XXXXXXX ,_______ ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     _______ ,XXXXXXX ,XXXXXXX ,PASTEX  ,     _______     ,_______ ,_______ ,        _______ ,_______ ,    _______      ,QUITAPP ,_______ ,XXXXXXX ,_______
  //└────────┴────────┴────────┴────────┘    └────────┘   └────────┴────────┘       └────────┴────────┘   └────────┘    └────────┴────────┴────────┴────────┘
  ),
     [_FN] = LAYOUT(
  //┌────────┬────────┬────────┬────────┬────────┬────────┐                                           ┌────────┬────────┬────────┬────────┬────────┬────────┐
     _______ ,XXXXXXX ,XXXXXXX ,XXXXXXX ,XXXXXXX ,XXXXXXX ,                                            XXXXXXX ,SECRET1 ,SECRET2 ,XXXXXXX ,XXXXXXX ,JIGGLER ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐                         ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     VOLUP   ,VS_SPLIT,WLEFT   ,WMAX    ,WRIGHT  ,VS_EXP  ,LBRC    ,                          LBRC    ,XXXXXXX ,VS_ALL  ,VS_UNDO ,VS_SHNK ,VS_TERM ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┤                         ├────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     VOLDN   ,VS_FRMT ,VS_FILE ,GOTOBAR ,VS_RUN  ,VS_SRCH ,SEARCH  ,                          CLIPBD  ,XXXXXXX ,VS_NEXT ,VS_SKIP ,VS_EXPD ,VS_SIDE ,_______ ,
  //├────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┐       ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┼────────┤
     BRIUP   ,_______ ,WDLEFT  ,WFULL   ,_______ ,VS_GIT  ,_______ ,_______ ,        _______ ,_______ ,XXXXXXX ,VS_COMLN,VS_COMBK,VS_LINE ,VS_PROB ,_______ ,
  //├────────┼────────┼────────┼────────┼────┬───┴────┬───┼────────┼────────┤       ├────────┼────────┼───┬────┴───┬────┼────────┼────────┼────────┼────────┤
     BRIDN   ,_______ ,XXXXXXX ,XXXXXXX ,     _______     ,_______ ,_______ ,        _______ ,_______ ,    _______      ,XXXXXXX ,XXXXXXX ,_______ ,_______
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

// Define `ACTION_TAP_DANCE_FN_ADVANCED()` for each tapdance keycode, passing in `finished` and `reset` functions
qk_tap_dance_action_t tap_dance_actions[] = {
    [CLR] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, clear_finished, clear_reset),
    [SH_M] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, shiftm_finished, shiftm_reset)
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
      unregister_code(KC_LGUI);  //KC_LALT on Windows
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
