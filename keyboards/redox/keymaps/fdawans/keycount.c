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

#define SAVE_EVERY_MS 600000UL // 10 min; EEPROM only rewrites bytes that changed

static uint16_t counts[KEYCOUNT_LAYERS][MATRIX_ROWS][MATRIX_COLS];
static bool     dirty;
static uint32_t last_save;
static uint8_t  halvings; // how many times the counts were halved since the last reset (not saved)

_Static_assert(sizeof(counts) == EECONFIG_USER_DATA_SIZE, "set EECONFIG_USER_DATA_SIZE in config.h to the counter size");

static void save(void) {
    eeconfig_update_user_datablock(counts, 0, sizeof(counts));
    dirty     = false;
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
    if (dirty && timer_elapsed32(last_save) > SAVE_EVERY_MS) save();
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
