#pragma once
// Key press counters: how often each key is pressed, per layer. Counts only, never the order,
// so typed text and passwords cannot be rebuilt from them.
// Counting runs all the time. The counts are saved in the keyboard's EEPROM every 10 minutes,
// so they survive unplugging and moving the keyboard between PCs.
// No software is needed on the PC: the dump key makes the keyboard TYPE the report,
// so open an empty Notepad first.
#include <stdint.h>

#define KEYCOUNT_LAYERS 3

void keycount_init(void);                  // load saved counts (call once at start-up)
void keycount_task(void);                  // saves now and then (call every matrix scan)
void keycount_record(uint8_t layer, uint8_t row, uint8_t col);
void keycount_dump(void);  // types the counts as text
void keycount_reset(void); // sets every counter to 0 (and saves)
