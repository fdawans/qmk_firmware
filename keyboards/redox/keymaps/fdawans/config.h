#pragma once

// Tap-hold keys (Space/SYM, Backspace/NAV, Del/FN)
#define TAPPING_TERM 200
// Holding a layer key and tapping another key counts as "hold", even within TAPPING_TERM.
// Without this, a quick Space + symbol often types a space and a letter.
#define PERMISSIVE_HOLD
