LTO_ENABLE = yes

RGBLIGHT_ENABLE = yes  # layer colours
MOUSE_ENABLE = yes     # mouse reports for the jiggler (jiggler.c)
SRC += jiggler.c

# Opt-in keylogger (prints every key position to hid_listen):
#   qmk compile -kb redox/rev1 -km fdawans -e KEYLOGGER_ENABLE=yes
KEYLOGGER_ENABLE ?= no
ifeq ($(strip $(KEYLOGGER_ENABLE)), yes)
    CONSOLE_ENABLE = yes
    OPT_DEFS += -DKEYLOGGER_ENABLE
endif

# Login macros: code in secrets.c (committed), real strings in secrets_data.h (git-ignored).
# Without secrets_data.h the fake values in secrets_data.example.h are used. Skip entirely with NO_SECRETS=yes
ifneq ($(strip $(NO_SECRETS)), yes)
    SRC += secrets.c
endif
