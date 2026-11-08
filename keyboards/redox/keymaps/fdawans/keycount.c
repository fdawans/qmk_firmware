// Key press counters (see keycount.h).
// Report format, one block per layer:
//   layer 0
//   r0 12 0 5 ...      <- matrix row 0, one count per matrix column
//   ...
// Matrix [row, col] -> physical key: keyboards/redox/rev1/info.json ("matrix" of each key).
// When a counter would pass 65535, every counter is halved: the proportions stay correct.
#include QMK_KEYBOARD_H
#include <string.h>
#include "keycount.h"

// Saving: every SAVE_EVERY_MS, walk through the counters and store ONE every SAVE_STEP_MS.
// An EEPROM byte write takes ~3.4 ms and blocks the keyboard, so writing everything at once could
// freeze typing for a fraction of a second; spread out, a pass takes ~2 s and nobody notices.
// Only bytes that changed are rewritten. EEPROM cells are rated for 100,000 writes: a key pressed
// in every 10-min period is rewritten ~50 times per 8-hour day, so ~6 years at the rated minimum.
#define SAVE_EVERY_MS 600000UL // 10 min (lower = less lost on unplug, but faster EEPROM wear)
#define SAVE_STEP_MS 10
#define COUNTERS (KEYCOUNT_LAYERS * MATRIX_ROWS * MATRIX_COLS)
#define NOT_SAVING 0xFFFF

static uint16_t counts[KEYCOUNT_LAYERS][MATRIX_ROWS][MATRIX_COLS];
static bool     dirty;
static uint32_t last_save;
static uint16_t save_pos = NOT_SAVING; // next counter to store during a save pass
static uint16_t last_step;
static uint8_t  halvings; // how many times the counts were halved since the last reset (not saved)

_Static_assert(sizeof(counts) == EECONFIG_USER_DATA_SIZE, "set EECONFIG_USER_DATA_SIZE in config.h to the counter size");

// Save everything at once (start-up, reset, before a report: a short pause is fine there)
static void save(void) {
    eeconfig_update_user_datablock(counts, 0, sizeof(counts));
    dirty     = false;
    save_pos  = NOT_SAVING;
    last_save = timer_read32();
}

void keycount_init(void) {
    if (eeconfig_is_user_datablock_valid()) {
        eeconfig_read_user_datablock(counts, 0, sizeof(counts));
    } else {
        memset(counts, 0, sizeof(counts));
        save();
    }
    last_save = timer_read32();
}

void keycount_task(void) {
    if (save_pos == NOT_SAVING) {
        if (dirty && timer_elapsed32(last_save) > SAVE_EVERY_MS) {
            dirty    = false; // presses during the pass set it again for the next pass
            save_pos = 0;
        }
        return;
    }
    if (timer_elapsed(last_step) < SAVE_STEP_MS) return;
    last_step = timer_read();
    uint16_t *flat = &counts[0][0][0];
    eeconfig_update_user_datablock(&flat[save_pos], save_pos * sizeof(uint16_t), sizeof(uint16_t));
    if (++save_pos >= COUNTERS) {
        save_pos  = NOT_SAVING;
        last_save = timer_read32();
    }
}

static void halve_all(void) {
    uint16_t *p = &counts[0][0][0];
    for (uint16_t i = 0; i < sizeof(counts) / sizeof(counts[0][0][0]); i++) p[i] /= 2;
    halvings++;
}

void keycount_record(uint8_t layer, uint8_t row, uint8_t col) {
    if (layer >= KEYCOUNT_LAYERS || row >= MATRIX_ROWS || col >= MATRIX_COLS) return;
    if (counts[layer][row][col] == UINT16_MAX) halve_all();
    counts[layer][row][col]++;
    dirty = true;
}

void keycount_reset(void) {
    memset(counts, 0, sizeof(counts));
    halvings = 0;
    save();
}

static void send_number(uint16_t v) {
    char    buf[6];
    uint8_t i = sizeof(buf) - 1;
    buf[i]    = '\0';
    do {
        buf[--i] = (char)('0' + v % 10);
        v /= 10;
    } while (v && i);
    send_string(buf + i);
}

void keycount_dump(void) {
    if (dirty) save();
    if (halvings) {
        send_string("halved ");
        send_number(halvings);
        send_string(" times\n");
    }
    for (uint8_t l = 0; l < KEYCOUNT_LAYERS; l++) {
        send_string("layer ");
        send_number(l);
        send_string("\n");
        for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
            send_string("r");
            send_number(r);
            for (uint8_t c = 0; c < MATRIX_COLS; c++) {
                send_string(" ");
                send_number(counts[l][r][c]);
            }
            send_string("\n");
        }
    }
    send_string("end\n");
}
