#pragma once
// Human-like mouse jiggler. Plain C with no QMK dependency, so it can be simulated on a PC
// (see jiggler_sim.c). It never types visible text: it only moves the mouse, scrolls and
// back again, and sometimes taps F15 (a key with no default action on Windows).
// Optional (JG_CLICKS): every 10-20 min, minimise all windows, click near the top-right
// corner of the empty desktop, then restore the windows.
#include <stdbool.h>
#include <stdint.h>

// Output hooks, implemented by the keymap (or by the simulator)
void jg_mouse(int8_t dx, int8_t dy, int8_t wheel); // one relative mouse report
void jg_quiet_key(void);                           // tap a key that types nothing
void jg_minimize_all(void);                        // Win+M (minimise all windows, not a toggle)
void jg_restore_all(void);                         // Win+Shift+M (restore them)
void jg_click(void);                               // one left click

void jiggler_toggle(uint32_t now);
void jiggler_stop(void);
bool jiggler_is_on(void);
void jiggler_task(uint32_t now); // call often (every matrix scan)
