# Keymap roadmap

Parked for later (not in the current keymap):
- Caps Word key, SYM lock (TG), `~`, `` ` ``, `§`, `²`
- Launcher (Flow Launcher, Alt+Space) and a web-search shortcut
- Win+V clipboard history, Win+S search (tap Win to open Start for now)
- VSCode / window-snap / brightness shortcuts (macros still defined in keymap.c)
- Possibly turn Auto Shift off (real Shift keys exist now)
- Tune tap timing for Space (NAV layer-tap) if it misfires

Reach concerns to re-check after typing on it:
- Centre keys on the number row: `-` (6) and `è` (7)
- `=` and `+` at the far right of the number row

Decisions / rules learned
- The left thumb holds SYM and also presses the left bottom row, so SYM must not use keys 56-59 (left bottom row).
  Likewise NAV (right thumb) must not use the right bottom row.
- Backtick: added on SYM under F2 (macro: dead ` then Space). Optional for BigQuery. Required only for reserved words, special characters, or a dashed project ID
  outside a FROM clause; dashed project IDs work unquoted in FROM/TABLE. Parked. On Belgian AZERTY it is a dead key:
  if added, make a macro that types the backtick then a space.
- Brackets `[ ]` and `{ }` sit above the thumb keys (Tab / Enter and FN / Esc) for now; re-check with DAX.

Removed from keymap.c during cleanup (re-add if needed)
- VSCode shortcuts: format, run dbt, expand/shrink selection, explorer, git, search, terminal, problems,
  block/line comment, split editor, go to file/line, multi-cursor (select all/next, skip, undo).
- Old app launchers (Win+number per app, Explorer, search, clipboard, OneNote quick note, Spotify, Power BI),
  web-search macro (Win+1 then Ctrl+T), Ctrl+1..5 tab selectors, Alt+F4, last app, paste as plain text.
- Window snapping macros (Win+arrows are available on NAV), brightness keys, Caps Word, SYM lock,
  one-shot Alt, Auto Shift (turned off: real Shift keys exist).
- Should SYM become one-shot (tap then symbol)? Decided no: code often needs several symbols in a row
  (`()`, `!=`, `--`, `'%x%'`, `=$A$1`), so holding is better. PERMISSIVE_HOLD makes quick holds reliable.
- Removed from NAV to keep it simple (use the normal shortcuts on BASE instead): Undo, Cut, Copy, Paste,
  Redo, Select all, Shift+Enter, Shift+Tab, previous/next/close tab.
- Removed dedicated Save, Find, Replace keys: Ctrl+S/F/H are easy with Ctrl on the Tab thumb.
- Removed Fill down and Run keys (Ctrl+D, Ctrl+Enter are easy with thumb Ctrl) and the single-key Alt+Tab (Alt is on the home-row pinky; Alt+Tab = Alt + Tab thumb).
