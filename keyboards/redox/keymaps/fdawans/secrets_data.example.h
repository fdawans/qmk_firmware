// FAKE login data, safe to commit. Used when secrets_data.h does not exist.
// To use your own: copy this file to secrets_data.h (git-ignored) and replace the values.
// The strings end up in the firmware and can be read back from the keyboard,
// so do not use high-value passwords.
#pragma once

#define SECRET_PASSWORD "change-me"
#define SECRET_EMAIL "first.last@example.com"
#define SECRET_DOMAIN_USER "DOMAIN\\user"  /* write a backslash as two */
