// Copy to secrets.c (git-ignored) and fill in. Strings are readable from the
// firmware image, so do not use high-value passwords.
#include "fd_keycodes.h"
// Make SEND_STRING type characters for a Belgian AZERTY host layout
#include "sendstring_belgian.h"

#define ENTER_DELAY 1500 // ms between typing and pressing Enter
#define PW "change-me"

bool process_record_secrets(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return true;
    }
    switch (keycode) {
        case SECRET1: // Ctrl+Alt+Del, wait, password
            SEND_STRING(SS_LCTL(SS_LALT(SS_TAP(X_DELETE))) SS_DELAY(500) PW SS_DELAY(ENTER_DELAY) SS_TAP(X_ENTER));
            return false;
        case SECRET2: // email, Tab, password
            SEND_STRING("user@example.com" SS_TAP(X_TAB) PW SS_DELAY(ENTER_DELAY) SS_TAP(X_ENTER));
            return false;
        case SECRET3: // domain\user, Tab, password
            SEND_STRING("DOMAIN\\user" SS_TAP(X_TAB) PW SS_DELAY(ENTER_DELAY) SS_TAP(X_ENTER));
            return false;
        case SECRET4: // password only
            SEND_STRING(PW SS_DELAY(ENTER_DELAY) SS_TAP(X_ENTER));
            return false;
    }
    return true;
}
