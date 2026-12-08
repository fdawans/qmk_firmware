# fdawans keymap for the Redox (rev1)

Colemak-DH letters, sent as Belgian AZERTY key codes on Windows (keeps the Colemak muscle memory from the old
layout; the laptop keyboard stays plain AZERTY). Two layers on the thumbs (SYM, NAV).
Open `keymap_viewer.html` for a picture of every layer, or print `keymap_cheatsheet.html` (all layers on one A4 page).
Regenerate both with `python keymap_viewer.py`.
Set Windows to a Belgian AZERTY input layout on every PC (e.g. "Belgian (Period)"): the keymap sends Belgian key
codes, so on a French layout many symbols come out wrong. Check with the layout test key (NAV, under Win+3).

## Thumbs
| | Left | | | Right | | |
|---|---|---|---|---|---|---|
| Upper | | Tab (hold: Ctrl) | Del | Secret 3 | Secret 4 | |
| Lower | Space (hold: SYM) | Secret 1 | Secret 2 | Esc | Enter | Backspace (hold: NAV) |

- Hold Tab a moment before the letter to get Ctrl (Ctrl+C/V/Z/S/F/H/D, Ctrl+Enter...). A quick Tab then letter stays Tab.
- Each secret types a login and presses Enter. Secrets 1-2 sit on the lower left thumb keys, so a stray thumb press sends a password.

## Left half only
The left half works alone: plug the USB cable into it. You keep BASE left, SYM and Ctrl, but lose everything on
the right half: Enter, Backspace, Esc, the right Shift and the whole NAV layer (arrows, Win+1..0, key-count report,
layout test, Clear stuck keys), because NAV is held with the right thumb. Key counts are kept in the half on USB.

## Layers
- **BASE**
  - Number row: Snip (Win+Shift+S), digits 1-0, Vol+.
  - Letters: Colemak-DH (`QWFPB JLUY` / `ARSTG MNEIO` / `ZXCDV KH`). Centre keys: Play/Pause, Next (top), `( )` (home).
  - `'` top-right pinky; `, . -` right of H; `=` right of O; bottom row: `! + è` (left), `é / ?` (right).
  - Outer left: Snip, Win+V (clipboard), Alt, Shift, mouse jiggler (bottom-left corner). Outer right: Vol+, Vol-, `=`, Shift, Task Manager (bottom-right corner).
- **SYM** (hold the left thumb)
  - F1-F10 on the number row. Pairs: `( )` under F4/F5, `[ ]` under F6/F7, `{ }` under `= &`, `< >` under `à +`.
  - Home rows: `à + $ = &` (left), `" - _ * %` (right).
  - Home row by usage; mnemonics elsewhere: `$` on S, `ù` on U, `#` on H, `à` on A, `ç` on C.
    `@` on Q, backtick on W, `€` on F, dead `¨` (ë ï ü) on Y, dead `^` (ê û ô î â) on K.
  - Right bottom: `# ; : |` above `H , . -` (so `;` sits on comma, `:` on dot), backslash above `/`.
  - The left bottom row stays empty: that thumb is holding the layer.
- **NAV** (hold the right thumb)
  - Win+1..0 on the number row (taskbar apps in pinned order). Type key counts under Win+1, reset counts on the bottom-left corner, Clear stuck keys under Win+5.
  - Left home row: Ctrl, Alt, Shift, Win to hold with the arrows (word jump, selection, window snapping).
  - Right: arrows in an inverted T, Home/End beside Up, PgUp/PgDn on the pinky, Del and Backspace (auto-repeat).

Underglow: green = SYM, red = NAV, purple = mouse jiggler on, off = BASE.

## Mouse jiggler
The bottom-left corner key starts it; pressing any other key stops it. It behaves like a hand resting on the mouse:
bursts of 1-3 short eased moves with a small wobble every 15-90 s (random), an occasional scroll that is scrolled
back, and sometimes an F15 tap (no visible effect). It never types text, and it pulls the cursor back when it
drifts more than ~250 px. Every 10-20 min it also minimises all windows (Win+M), clicks 40 px in from the
top-right corner of the desktop and restores the windows (Win+Shift+M); set `JG_CLICKS 0` in `jiggler.c` to turn that off.
Risk: if a window stays visible (always-on-top, dialog, full screen, remote desktop), that click lands near its Close button.
Code: `jiggler.c`; PC simulation of one hour: `gcc -O2 -o jiggler_sim jiggler_sim.c jiggler.c && ./jiggler_sim`.

## Key counters (usage statistics)
The keyboard counts how often each key is pressed, per layer (counts only, never the order, so text and
passwords cannot be rebuilt). Nothing is installed on the PC: open an empty Notepad, hold NAV and press the key
under Win+1, and the keyboard types the report. The reset key is on NAV's bottom-left corner, out of the way. Counts are saved in the
keyboard's EEPROM every 10 minutes (spread over ~2 s so typing never stalls, and before each report), so they survive unplugging and moving between PCs;
only the reset key clears them. If a counter would pass 65535, all counts are halved (proportions stay right). Code: `keycount.c`.

## Build and flash
```
qmk compile -kb redox/rev1 -km fdawans
```
Flash `redox_rev1_base_fdawans.hex` with QMK Toolbox: press reset on one half, flash, then the other half.

## Secrets
`secrets.c` (committed) holds the login macros and the usernames. Only the password is private: create
`secrets_data.h` (git-ignored) next to it with one line, `#define SECRET_PASSWORD "your password"`.
Without it the build uses a fake password. The password is stored in the firmware and can be read back from
the keyboard, so do not use a high-value one. Build without the macros: `qmk compile -kb redox/rev1 -km fdawans -e NO_SECRETS=yes`.

## Other files
- `ROADMAP.md`: open questions, parked ideas, decisions and what was removed.
- `FREQUENCY.md`, `symbol_freq.py`: letter/symbol frequency notes and a counter for your own files.
- `keymap_viewer.py`, `keymap_viewer.html`, `keymap_cheatsheet.html`: layer pictures generated from `keymap.c`.
- `jiggler.c`, `jiggler.h`, `jiggler_sim.c`: mouse jiggler and its PC simulation.
