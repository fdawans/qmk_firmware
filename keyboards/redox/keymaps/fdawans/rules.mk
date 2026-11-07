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

# Secrets: put them in secrets.c (copy secrets.example.c). Skip with NO_SECRETS=yes
ifneq ($(strip $(NO_SECRETS)), yes)
    ifneq ($(wildcard $(KEYMAP_PATH)/secrets.c),)
        SRC += secrets.c
    endif
endif
