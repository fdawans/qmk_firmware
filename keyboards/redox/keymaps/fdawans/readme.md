# Custom Layout for Redox
## Based on Colemak DHM + AZERTY Belgian

[Link to keyboard layout](http://www.keyboard-layout-editor.com/#/gists/7d99ab5455cf27feaf28daeef1806582)

## Features
1. Autoshift on alphas
2. Sticky Keys for Ctrl, Shift, Alt (no need to hold)
3. Tap Dance on ' / ", , home / pgup, end / pgdn keys
4. RGB per layer
5. Optimized for AZERTY Belgian keyboard layout on Windows
6. Macros for dead keys (ë, ô, ê)
7. Keylogger
8. Mouse keys on right hand
9. Shortcut keys for Ditto (clipboard manager), Flow Launcher, Snipping Tool, Task Manager, MouseJiggler (prevents idle computer)
10. Alt+Tab on a single key with timer

## Layers
1. Colemak DHm + Main Symbols
2. Caps Lock
3. Numpad + Extra Symbols
4. Navigation
5. Function + Shortcuts

## Issues
1. Custom autoshift via TapDance to allow long press on m for shift + m on a non QWERTY layout (fixed)
2. Delay while using sticky Windows key: OSM(MOD_LGUI) 
3. Keylogger is working with layer information but output file has to be cleaned in Python

## Changelog
- First upload to QMK repo

## Credits 
- Redox keyboard designed by Mattia Dal Ben.
- This keymap is based off the default keymap for the Redox keyboard, available here and also build by Mattia Dal Ben.
- This layout uses QMK keyboard controller firmware.

## Inspiration 
Colemak Mod DH: https://colemakmods.github.io/mod-dh/
Gergely Nagy layout: https://github.com/algernon/ergodox-layout & blog at https://asylum.madhouse-project.org/blog/tags/ergodox/
Miguel Palhas layout: https://github.com/naps62/ergodox-heatmap-generator
Xah Lee tips: http://xahlee.info/kbd/keyboard_blog.html

## Tools 
- Win Vind
Keyboard navigation in Windows (Vimium-like)
https://github.com/pit-ray/win-vind

- Code Ace Jumper
Keyboard navigation in VSCode (Vimium-like)
https://github.com/lucax88x/CodeAceJumper

- Flow Launcher
App Launcher / Search / Web Search / Shell
https://flow-launcher.github.io/#/

- Ditto
Clipboard Manager
https://ditto-cp.sourceforge.io/

- Mousejiggler by DIYCharles
Moves mouse every x seconds
https://github.com/DIYCharles/MouseJiggler

- Keylogger (from Gergely Nagy & Miguel Palhas)
For every key press, the keyboard will output a JSON-formatted line containing the position of the key in the matrix. 
This allows one to collect usage information, and to build analytics over it, such as a heat map.
Keyboard output can be caught using hid_listen - WinHIDListen.exe: https://www.pjrc.com/teensy/hid_listen.html
This functionality is enabled by default (via KEYLOGGER_ENABLE and AUTOLOG_ENABLE in Makefile).

- KeyMouse (unused)
Keyboard navigation in Windows (Vimium-like)
https://github.com/iscooool/KeyMouse