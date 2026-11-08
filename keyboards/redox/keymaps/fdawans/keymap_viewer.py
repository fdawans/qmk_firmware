#!/usr/bin/env python3
"""Generate keymap_viewer.html from keymap.c (layers) + redox/rev1/info.json (geometry).

Run:  python keymap_viewer.py        (from anywhere)
Secrets are never printed: SECRET1..4 only show as "Secret 1..4".
"""
import html
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
KEYMAP = (HERE / "keymap.c").read_text(encoding="utf-8")
INFO = json.loads((REPO / "keyboards/redox/rev1/info.json").read_text(encoding="utf-8"))
GEOM = INFO["layouts"]["LAYOUT"]["layout"]

# token -> (label, category)  category drives the colour
LBL = {
    "CLR_KB": ("Clear\nkeys", "sys"), "SAVE": ("Save\nCtrl+S", "sys"),
    "KC_ESC": ("Esc", "mod"), "KC_TAB": ("Tab", "mod"), "KC_BSPC": ("Bksp", "mod"), "KC_DEL": ("Del", "mod"), "KC_LSFT": ("Shift", "mod"), "KC_RSFT": ("Shift", "mod"),
    "KC_LCTL": ("Ctrl", "mod"), "KC_RCTL": ("Ctrl", "mod"), "KC_LALT": ("Alt", "mod"), "KC_LGUI": ("Win", "mod"), "KC_RGUI": ("Win", "mod"),
    "SNIP": ("Snip\n(Win+Shift+S)", "sys"), "FN_DEL": ("Del\n(hold: FN)", "layer"), "BE_DIAE": ("¨ dead\n(ë ï ü)", "acc"),
    "KC_F1": ("F1", "sys"), "KC_F2": ("F2", "sys"), "KC_F3": ("F3", "sys"), "KC_F4": ("F4", "sys"), "KC_F5": ("F5", "sys"), "KC_F6": ("F6", "sys"), "KC_F7": ("F7", "sys"), "KC_F8": ("F8", "sys"), "KC_F9": ("F9", "sys"), "KC_F10": ("F10", "sys"), "KC_F11": ("F11", "sys"), "KC_F12": ("F12", "sys"),
    "CNT_DUMP": ("Type key\ncounts", "sys"), "CNT_RESET": ("Reset\ncounts", "sys"),
    "CTL_TAB": ("Tab\n(hold: Ctrl)", "thumb"), "BTICK": ("`", "sym"), "CMNT": ("Comment\nCtrl+:", "edit"), "WINV": ("Win+V\nclipboard", "sys"), "FIND": ("Find\nCtrl+F", "edit"), "REPL": ("Replace\nCtrl+H", "edit"),
    "RUNQ": ("Run\nCtrl+Enter", "edit"), "FILLD": ("Fill down\nCtrl+D", "edit"), "FLTR": ("Filter\nCtrl+Shift+L", "edit"),
    "KC_VOLU": ("Vol +", "media"), "KC_VOLD": ("Vol −", "media"),
    "KC_ENT": ("Enter", "thumb"), "SYM_SPC": ("Space\n(hold: SYM)", "layer"),
    "NAV_BSPC": ("Bksp\n(hold: NAV)", "layer"), "MO(_FN)": ("FN\n(hold)", "layer"),
    "BE_COMM": (",", "sym"), "BE_DOT": (".", "sym"), "BE_QUES": ("?", "sym"), "BE_SECT": ("§", "sym"), "BE_HASH": ("#", "sym"), "BE_AMPR": ("&", "sym"),
    "BE_EACU": ("é", "acc"), "BE_EGRV": ("è", "acc"), "BE_AGRV": ("à", "acc"), "BE_CCED": ("ç", "acc"),
    "BE_UGRV": ("ù", "acc"), "EURO": ("€", "acc"), "DCIR": ("^ dead\n(ê û ô)", "acc"),
    "BE_EXLM": ("!", "sym"), "AT": ("@", "sym"), "HASH": ("#", "sym"), "BE_DLR": ("$", "sym"),
    "BE_PERC": ("%", "sym"), "BE_AMPR": ("&", "sym"), "BE_ASTR": ("*", "sym"), "BE_TILD": ("~", "sym"),
    "BE_GRV": ("`", "sym"), "LCBR": ("{", "brk"), "LBRC": ("[", "brk"), "BE_LPRN": ("(", "brk"),
    "LESSTN": ("<", "brk"), "BE_DQUO": ('"', "sym"), "PIPE": ("|", "sym"), "MORETN": (">", "brk"),
    "BE_RPRN": (")", "brk"), "RBRC": ("]", "brk"), "RCBR": ("}", "brk"), "BSLS": ("\\", "sym"),
    "BE_SLSH": ("/", "sym"), "BE_UNDS": ("_", "sym"), "BE_QUOT": ("'", "sym"), "BE_MINS": ("-", "sym"),
    "BE_PLUS": ("+", "sym"), "BE_EQL": ("=", "sym"), "BE_SCLN": (";", "sym"), "BE_COLN": (":", "sym"),
    "KC_PGUP": ("PgUp", "nav"), "KC_PGDN": ("PgDn", "nav"), "KC_HOME": ("Home", "nav"), "KC_END": ("End", "nav"),
    "KC_UP": ("↑", "nav"), "KC_DOWN": ("↓", "nav"), "KC_LEFT": ("←", "nav"), "KC_RIGHT": ("→", "nav"),
    "SH_ENT": ("Shift\n+Enter", "nav"), "SH_TAB": ("Shift\n+Tab", "nav"), "SEL": ("Select\nall", "edit"),
    "ALT_TAB": ("Alt+Tab", "sys"), "UNDO": ("Undo", "edit"), "REDO": ("Redo", "edit"), "CUT": ("Cut", "edit"),
    "COPY": ("Copy", "edit"), "PASTE": ("Paste", "edit"), "LEFTTAB": ("Tab ←", "nav"), "RIGHTTAB": ("Tab →", "nav"),
    "QUITTAB": ("Close\ntab", "nav"),
    "DESK_L": ("Desktop ←", "sys"), "DESK_R": ("Desktop →", "sys"), "TASKV": ("Task\nview", "sys"),
    "SHOWD": ("Show\ndesktop", "sys"), "TASKM": ("Task\nmanager", "sys"),
    "VOLUP": ("Vol +", "media"), "VOLDN": ("Vol −", "media"), "KC_MUTE": ("Mute", "media"),
    "KC_MPLY": ("Play\n/Pause", "media"), "KC_MPRV": ("Prev", "media"), "KC_MNXT": ("Next", "media"),
    "SECRET1": ("Secret 1", "secret"), "SECRET2": ("Secret 2", "secret"),
    "SECRET3": ("Secret 3", "secret"), "SECRET4": ("Secret 4", "secret"), "JIGGLER": ("Mouse\njiggler", "sys"),
}
for i in range(10):
    LBL["LGUI(KC_%d)" % i] = ("Win+%d\n(taskbar %d)" % (i, i if i else 10), "app")
for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ":
    LBL["BE_" + c] = (c, "letter")
for d in "0123456789":
    LBL["BE_" + d] = (d, "digit")

CATS = {
    "letter": "Letters", "digit": "Digits", "sym": "Symbols", "brk": "Brackets / < >", "acc": "Accents / €",
    "mod": "Modifiers", "thumb": "Thumb keys", "layer": "Layer keys (hold)", "nav": "Navigation",
    "edit": "Edit shortcuts", "app": "Win+number (taskbar apps)", "sys": "System / shortcuts",
    "media": "Media", "secret": "Secrets (macros)", "none": "Unused", "trns": "Falls through to base",
}


def parse_layers(src):
    layers = []
    for m in re.finditer(r"\[(_\w+)\]\s*=\s*LAYOUT\((.*?)\n\s*\),", src, re.S):
        name, body = m.group(1), m.group(2)
        desc = ""
        lines = []
        for ln in body.splitlines():
            st = ln.strip()
            if st.startswith("//"):
                if not st.startswith("//┌") and not st.startswith("//├") and not st.startswith("//└") and not desc:
                    desc = st[2:].strip()
                continue
            lines.append(ln)
        toks = [t.strip() for t in re.split(r",(?![^()]*\))", " ".join(lines)) if t.strip()]
        layers.append((name, desc, toks))
    return layers


def label(tok):
    if tok == "_______":
        return ("", "trns")
    if tok == "XXXXXXX":
        return ("", "none")
    return LBL.get(tok, (tok, "sys"))


layers = parse_layers(KEYMAP)
assert layers and all(len(t) == 70 for _, _, t in layers), [(n, len(t)) for n, _, t in layers]
base_tokens = layers[0][2]

U = 56
out_layers = []
for name, desc, toks in layers:
    keys = []
    for g, tok in zip(GEOM, toks):
        lab, cat = label(tok)
        if cat == "trns" and name != "_BASE":
            lab = label(base_tokens[len(keys)])[0]
        keys.append({"x": g["x"] * U, "y": g["y"] * U, "w": g.get("w", 1) * U, "h": g.get("h", 1) * U,
                     "label": lab, "cat": cat, "raw": tok if not tok.startswith("SECRET") else tok})
    out_layers.append({"name": name.lstrip("_"), "desc": desc, "keys": keys})

W = max(k["x"] + k["w"] for l in out_layers for k in l["keys"]) + 4
H = max(k["y"] + k["h"] for l in out_layers for k in l["keys"]) + 4

U2 = U
parts = []
for L in out_layers:
    ks = "".join(
        '<div class="k %s%s" title="%s" style="left:%dpx;top:%dpx;width:%dpx;height:%dpx;background:var(--%s)">%s</div>'
        % (k["cat"], " big" if (len(k["label"]) <= 2 or re.fullmatch(r"F\d+", k["label"])) else (" sm" if max(len(x) for x in k["label"].split(chr(10))) > 8 else ""), html.escape(k["raw"]), k["x"], k["y"], k["w"] - 4, k["h"] - 4,
           k["cat"], html.escape(k["label"]))
        for k in L["keys"])
    parts.append('<section><h2>%s</h2><p class="desc">%s</p><div class="scroll"><div class="board" style="width:%dpx;height:%dpx">%s</div></div></section>'
                 % (html.escape(L["name"]), html.escape(L["desc"]), W, H, ks))
legend = "".join('<span><i style="background:var(--%s)"></i>%s</span>' % (c, html.escape(n)) for c, n in CATS.items())
STYLE = """:root{--bg:#f7f7f5;--fg:#1d1d1b;--mut:#6b6b66;--card:#fff;--line:#d9d8d2;
--letter:#fff;--digit:#eef0f4;--sym:#fdf1d6;--brk:#fbe2b8;--acc:#e8def8;--mod:#dfe3e8;--thumb:#cfe8ff;--layer:#b9d8f7;
--nav:#d7f0dc;--edit:#c8ebd0;--app:#ffe0e0;--sys:#e9e9e4;--media:#e0f2f1;--secret:#ffc9c9;--none:#e3e2dc;--trns:transparent}
@media (prefers-color-scheme:dark){:root{--bg:#161615;--fg:#ececea;--mut:#a3a39c;--card:#1f1f1d;--line:#3a3a36;
--letter:#2b2b29;--digit:#26292f;--sym:#4a4026;--brk:#5a4620;--acc:#3b3354;--mod:#34383e;--thumb:#1f3b57;--layer:#27507a;
--nav:#1f4129;--edit:#265233;--app:#573030;--sys:#2d2d2a;--media:#1f4040;--secret:#6b2a2a;--none:#2c2c29}}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--fg);font:14px/1.4 system-ui,sans-serif;padding:16px}
h1{font-size:18px;margin:0 0 4px}h2{font-size:16px;margin:22px 0 2px}p.s,.desc{margin:0 0 10px;color:var(--mut)}
.scroll{overflow-x:auto;padding-bottom:8px}.board{position:relative}
.k{position:absolute;border:1px solid var(--line);border-radius:7px;display:flex;align-items:center;justify-content:center;text-align:center;
font-size:13px;line-height:1.15;white-space:pre-line;padding:2px;overflow:hidden}
.k.big{font-size:17px;font-weight:600}.k.sm{font-size:10px}.k.trns{border:1px dashed var(--mut);opacity:.8;color:var(--mut);font-style:italic}.k.none{background:var(--none);border:1px solid var(--line)}
.legend{display:flex;flex-wrap:wrap;gap:8px 14px;margin-top:14px;color:var(--mut);font-size:12px}
.legend i{display:inline-block;width:14px;height:14px;border-radius:4px;border:1px solid var(--line);vertical-align:-3px;margin-right:5px}"""
page = ('<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">'
        '<title>Redox keymap viewer</title><style>%s</style></head><body><h1>Redox keymap (Belgian AZERTY, Windows)</h1>'
        '<p class="s">All layers, no JavaScript. Dashed keys fall through to the base layer (shown faded). Hover a key for its keycode.</p>%s'
        '<div class="legend">%s</div></body></html>' % (STYLE, "".join(parts), legend))
(HERE / "keymap_viewer.html").write_text(page, encoding="utf-8")
print("wrote", HERE / "keymap_viewer.html", [l["name"] for l in out_layers])
