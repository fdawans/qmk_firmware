#pragma once
#include QMK_KEYBOARD_H

// Custom keycodes (shared with secrets.c)
enum custom_keycodes {
    CLR_KB = SAFE_RANGE,
    JIGGLER,
    BTICK,
    CNT_DUMP,
    CNT_RESET,
    KB_TEST,
    SECRET1,
    SECRET2,
    SECRET3,
    SECRET4
};

bool process_record_secrets(uint16_t keycode, keyrecord_t *record);
