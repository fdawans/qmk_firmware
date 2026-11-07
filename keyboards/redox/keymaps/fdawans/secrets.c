// Login macros (keys SECRET1-4 on BASE, above the thumbs).
// This file holds only code and can be committed. The real strings live in secrets_data.h,
// which is git-ignored. Without it, the fake values from secrets_data.example.h are used.
#include "fd_keycodes.h"
// Make SEND_STRING type characters for a Belgian AZERTY host layout
#include "sendstring_belgian.h"

#if __has_include("secrets_data.h")
#    include "secrets_data.h"
#else
#    include "secrets_data.example.h"
#endif

#define CAD_DELAY 500    // ms to wait after Ctrl+Alt+Del for the sign-in screen
#define ENTER_DELAY 1500 // ms between typing and pressing Enter

bool process_record_secrets(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return true;
    }
    switch (keycode) {
        case SECRET1: // Ctrl+Alt+Del, wait, password, Enter
            SEND_STRING(SS_LCTL(SS_LALT(SS_TAP(X_DELETE))) SS_DELAY(CAD_DELAY) SECRET_PASSWORD SS_DELAY(ENTER_DELAY) SS_TAP(X_ENTER));
            return false;
        case SECRET2: // email, Tab, password, Enter
            SEND_STRING(SECRET_EMAIL SS_TAP(X_TAB) SECRET_PASSWORD SS_DELAY(ENTER_DELAY) SS_TAP(X_ENTER));
            return false;
        case SECRET3: // domain\user, Tab, password, Enter
            SEND_STRING(SECRET_DOMAIN_USER SS_TAP(X_TAB) SECRET_PASSWORD SS_DELAY(ENTER_DELAY) SS_TAP(X_ENTER));
            return false;
        case SECRET4: // password, Enter
            SEND_STRING(SECRET_PASSWORD SS_DELAY(ENTER_DELAY) SS_TAP(X_ENTER));
            return false;
    }
    return true;
}
