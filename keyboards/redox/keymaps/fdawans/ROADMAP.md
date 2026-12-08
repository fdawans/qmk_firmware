# Keymap roadmap

## To check after flashing
- Colemak-DH letters (Nov 2026): reset the key counters once after flashing (old counts were AZERTY positions).
  Watch `'` (top-right pinky) and `-` (right of .), the two keys that moved for it.
- Both PCs on Belgian AZERTY (home PC switched from French). Layout test key (NAV, under Win+3) must type exactly:
  @#$%&*()_+-=[]{}|\;:'",.<>/? 0123456789 AZaz
- Underglow: white flash at start-up, green while holding Space, red while holding Backspace.
- `( )` is on both the BASE centre keys and SYM (under F4/F5). Keep the one you actually use, drop the other.
- Tab/Ctrl: a quick Tab then letter must stay Tab; a short hold must give Ctrl. Adjust TAPPING_TERM if needed.
- Space/SYM and Backspace/NAV holds (PERMISSIVE_HOLD is on for them).
- Secrets 1-2 are now on the lower left thumb keys (Tab and Del moved up): watch for accidental presses (each types a password and Enter).
- Left half alone (Dec 2026): plug USB into the left half; check it starts without the right half. NAV is out of reach that way.
- Belgian characters: `@ # \ | €`, dead `^` and `¨`, backtick key, accents.
- Mouse jiggler: watch it in Notepad/Paint for a few minutes; check that any key stops it and the purple light goes off.
  Safest first test: a Windows VM with USB passthrough (VirtualBox/VMware). Watch the desktop-click routine once with
  your normal windows open. jiggler_sim.c could not be re-run after adding the click routine: Windows Application Control
  blocks freshly compiled .exe files. Task Manager key.
- Fill the free BASE keys only from real annoyances after a week or two (bottom row next to `!`, centre bottom, right bottom).

## Parked ideas
- Caps Word key (one-word capitals, useful for SQL keywords), SYM lock (TG).
- `~`, `§`, `°`, `²`, `ë ï` already via dead `¨`, `œ` (none).
- Launcher (Flow Launcher, Alt+Space) and a web-search shortcut.
- Win+letter shortcuts (Win+E, Win+R, Win+I, Win+D, Win+L, Win+.): the Win key only exists on NAV, where letters are remapped.
- Task view, virtual desktops, previous track, Mute, F11/F12, brightness.
- VSCode shortcuts (format, terminal, multi-cursor, go to file/line...).

## Decisions
- Letters are Colemak-DH, not AZERTY: the old layout on this board was Colemak and that muscle memory is still there.
  The laptop keyboard stays AZERTY; Windows stays on Belgian AZERTY and the board sends matching codes.
- Ctrl lives on the Tab thumb (hold). Alt is on the left home-row pinky, so Alt+Tab = Alt + Tab thumb.
- No dedicated keys for standard shortcuts (Save, Find, Replace, Run, Fill down, Filter, Undo, Copy, Paste...):
  Ctrl+key is simpler and keeps normal muscle memory.
- SYM is held, not one-shot: code often needs several symbols in a row (`()`, `!=`, `--`, `'%x%'`, `=$A$1`).
- Mouse jiggler never types text (only mouse moves, scroll-and-back, F15): typing blind could land in a chat or a query editor.
  Optional desktop click every 10-20 min (Win+M, top-right corner, click, Win+Shift+M); JG_CLICKS 0 disables it.
  Teams presence only needs input, so the click is not required for that.
- Auto Shift off: real Shift keys exist; Auto Shift adds delay and stray capitals.
- The left thumb holds SYM and also presses the left bottom row, so SYM leaves that row empty.
  Likewise NAV (right thumb) leaves the right bottom row empty.
- Backtick: optional in BigQuery (needed for reserved words, special characters, or a dashed project ID outside FROM).
  On Belgian AZERTY it is a dead key, so the backtick key sends it followed by a space.
- `-` is on both BASE and SYM (frequent in French and SQL). `"` sits on the SYM home row; `#` moved to the bottom row.

## Removed (history)
- FN layer (folded into BASE and NAV).
- Comment key (Ctrl+:), Run, Find, Replace, Save, Fill down, Filter keys.
- NAV edit keys (Undo, Cut, Copy, Paste, Redo, Select all), Shift+Enter, Shift+Tab, tab switching, timed single-key Alt+Tab.
- Right Alt and right Ctrl.
- Old app launchers (Win+number per app), Ctrl+1..5 tab selectors, Alt+F4, last app, paste as plain text.
- Window-snap macros (Win+arrows work on NAV), one-shot Alt, Caps Word, Auto Shift.

## Open items (after the external review, Nov 2026)
Very relevant
- Ctrl exists only on the left thumb (Tab hold), so Ctrl + another left-thumb key is awkward:
  Ctrl+Space (BigQuery autocomplete, Excel select column), Ctrl+Del (delete word), and the comment shortcut
  (Ctrl+: on AZERTY, with ':' on SYM which the same thumb holds). Idea: a second Ctrl on the right
  (Enter hold = Ctrl, or a free right-hand key).
- Key counters are in (keycount.c; NAV: report under Win+1, reset on the bottom-left corner), saved in EEPROM every 10 min. They live in the
  half plugged into USB: keep plugging the same half. Not tested on the board yet. Next: let keymap_viewer.py read a saved report
  and colour each key by use (heatmap), then decide swaps such as `=` on BASE from real data.
Relevant
- SQL comment in BigQuery: find the working shortcut on Belgian AZERTY (shortcut panel / F1 in the editor).
- `=` and `+` are now on BASE too (= right of O, + bottom row left); ? sits next to /. Check with the counts.
- Shift + a BASE punctuation key gives the AZERTY shifted character (Shift+, = ?, Shift+- = _, Shift+= = +,
  Shift+' = 4, Shift+é = 2, Shift+è = 7), and there is no É. Key overrides could fix it if it bothers.
Somewhat relevant
- `~` on SYM.
- BigQuery: Ctrl+E (run selection), Ctrl+Shift+F (format); Excel: F4 (on SYM), Alt+=, Shift+Space, Ctrl+1;
  Power BI DAX: Ctrl+Shift+L, Ctrl+Alt+Up/Down, Alt+Up/Down, Shift+Alt+Left/Right, Ctrl+G. All reachable as
  normal combos; no dedicated keys planned.
- Ctrl+Enter in Excel fills every selected cell: be careful when a range is selected.
- Jiggler scroll-and-back may move the view in Excel; set the scroll chance to 0 if it bothers.
