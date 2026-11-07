# fdawans keymap for the Redox (rev1)

Belgian AZERTY on Windows. Close to a standard keyboard, with three layers on the thumbs.
Open `keymap_viewer.html` for a picture of every layer (regenerate it with `python keymap_viewer.py`).

## Thumbs
| Left | | | Right | | |
|---|---|---|---|---|---|
| Space (hold: SYM) | Tab (hold: Ctrl) | Del (hold: FN) | Esc | Enter | Backspace (hold: NAV) |

Above Esc: Comment (Ctrl+:). Ctrl+S/F/H/D/Enter etc. are typed normally with the Tab-thumb Ctrl.

## Layers
- **BASE**: digits on the number row, AZERTY letters, `( )` on the centre home keys,
  `, . ' -` after N, `? ` next to M, `! è` / `é /` on the bottom row. Outer keys: Snip, Alt (home row), Shift, Win+V | Shift.
- **SYM** (hold left thumb): F1-F10 on the number row, `{ }` under F4/F5, `[ ]` under F8/F9,
  `à $ + = &` / `" - _ * %` on the home rows, `@` over A, backtick under F2, `< >` under `= &`, accents `à ç ù €`, dead `^` and `¨`.
  The left bottom row stays empty because the left thumb is holding the layer.
- **NAV** (hold right thumb): Win+1..0 on the number row (taskbar apps), arrows in an inverted T with
  Home/End, PgUp/PgDn, Del/Backspace with auto-repeat; Ctrl/Alt/Shift/Win on the left home row.
- **FN** (hold Del thumb): secrets 1-4, F11/F12, clear stuck keys, volume and media, virtual desktops, task view, Task Manager, mouse jiggler.

## Build and flash
```
qmk compile -kb redox/rev1 -km fdawans
```
Flash `redox_rev1_base_fdawans.hex` with QMK Toolbox: press reset on one half, flash, then the other half.

## Secrets
Copy `secrets.example.c` to `secrets.c` (git-ignored) and fill it in. The strings are stored in the firmware
and can be read back from the keyboard, so do not use high-value passwords.

## Other files
- `ROADMAP.md`: parked ideas and decisions.
- `FREQUENCY.md`, `symbol_freq.py`: letter/symbol frequency notes and a counter for your own files.
