LTO_ENABLE = yes

RGBLIGHT_ENABLE = yes  # layer colours
MOUSE_ENABLE = yes     # mouse reports for the jiggler (jiggler.c)
SRC += jiggler.c

SRC += keycount.c      # key press counters (types a report, no PC software needed)

# Login macros: code and usernames in secrets.c (committed), password in secrets_data.h (git-ignored).
# Without secrets_data.h a fake password is used. Skip entirely with NO_SECRETS=yes
ifneq ($(strip $(NO_SECRETS)), yes)
    SRC += secrets.c
endif
