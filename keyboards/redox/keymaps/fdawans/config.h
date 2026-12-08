#pragma once

// Tap-hold keys (Space/SYM, Backspace/NAV, Tab/Ctrl)
#define TAPPING_TERM 200
// Holding a layer key and tapping another key counts as "hold", even within TAPPING_TERM.
// Without this, a quick Space + symbol often types a space and a letter.
#define PERMISSIVE_HOLD
#define PERMISSIVE_HOLD_PER_KEY // off for Tab/Ctrl, see get_permissive_hold() in keymap.c

// Key counters saved in EEPROM: 3 layers x 10 matrix rows x 7 columns x 2 bytes (see keycount.c)
#define EECONFIG_USER_DATA_SIZE 420
