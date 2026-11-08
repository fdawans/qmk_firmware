#!/usr/bin/env python3
"""Draw the keymap from keymap.c (layers) + redox/rev1/info.json (key positions).

Writes two files next to this script:
  keymap_viewer.html     one large picture per layer, for the screen
  keymap_cheatsheet.html all layers on one A4 portrait page, for printing or a small window

Run:  python keymap_viewer.py   (from anywhere)
Secrets are never shown: SECRET1..4 only appear as "Secret 1..4".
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

# Colour groups (kept few on purpose)
GROUPS = {
    "char": "Letters and digits",
    "sym": "Symbols and accents",
    "mod": "Modifiers and thumb keys",
    "layer": "Layer keys (hold)",
    "nav": "Navigation",
    "sys": "Windows, apps, media, F-keys",
    "secret": "Login macros",
    "none": "Nothing",
    "trns": "Same as BASE",
}

# token -> (label, group)
LBL = {
    # modifiers and thumb keys
    "KC_ESC": ("Esc", "mod"), "KC_TAB": ("Tab", "mod"), "KC_BSPC": ("Bksp", "mod"), "KC_DEL": ("Del", "mod"),
    "KC_ENT": ("Enter", "mod"), "KC_LSFT": ("Shift", "mod"), "KC_RSFT": ("Shift", "mod"),
    "KC_LCTL": ("Ctrl", "mod"), "KC_RCTL": ("Ctrl", "mod"), "KC_LALT": ("Alt", "mod"),
    "KC_LGUI": ("Win", "mod"), "KC_RGUI": ("Win", "mod"),
    "CTL_TAB": ("Tab\n(hold Ctrl)", "mod"),
    # layer keys
    "SYM_SPC": ("Space\n(hold SYM)", "layer"), "NAV_BSPC": ("Bksp\n(hold NAV)", "layer"),
    # symbols and accents
    "BE_COMM": (",", "sym"), "BE_DOT": (".", "sym"), "BE_QUES": ("?", "sym"), "BE_EXLM": ("!", "sym"),
    "BE_QUOT": ("'", "sym"), "BE_DQUO": ('"', "sym"), "BE_MINS": ("-", "sym"), "BE_UNDS": ("_", "sym"),
    "BE_PLUS": ("+", "sym"), "BE_EQL": ("=", "sym"), "BE_ASTR": ("*", "sym"), "BE_SLSH": ("/", "sym"),
    "BSLS": ("\\", "sym"), "PIPE": ("|", "sym"), "BE_SCLN": (";", "sym"), "BE_COLN": (":", "sym"),
    "BE_PERC": ("%", "sym"), "BE_DLR": ("$", "sym"), "BE_AMPR": ("&", "sym"), "BE_HASH": ("#", "sym"),
    "AT": ("@", "sym"), "BE_TILD": ("~", "sym"), "BTICK": ("`", "sym"), "BE_SECT": ("§", "sym"),
    "BE_LPRN": ("(", "sym"), "BE_RPRN": (")", "sym"), "LBRC": ("[", "sym"), "RBRC": ("]", "sym"),
    "LCBR": ("{", "sym"), "RCBR": ("}", "sym"), "LESSTN": ("<", "sym"), "MORETN": (">", "sym"),
    "BE_EACU": ("é", "sym"), "BE_EGRV": ("è", "sym"), "BE_AGRV": ("à", "sym"), "BE_CCED": ("ç", "sym"),
    "BE_UGRV": ("ù", "sym"), "EURO": ("€", "sym"),
    "DCIR": ("^ dead\nê û ô", "sym"), "BE_DIAE": ("¨ dead\në ï ü", "sym"),
    # navigation
    "KC_UP": ("↑", "nav"), "KC_DOWN": ("↓", "nav"), "KC_LEFT": ("←", "nav"), "KC_RIGHT": ("→", "nav"),
    "KC_HOME": ("Home", "nav"), "KC_END": ("End", "nav"), "KC_PGUP": ("PgUp", "nav"), "KC_PGDN": ("PgDn", "nav"),
    # Windows, apps, media
    "SNIP": ("Snip", "sys"), "WINV": ("Win+V\nclipboard", "sys"), "TASKM": ("Task\nmanager", "sys"),
    "JIGGLER": ("Mouse\njiggler", "sys"), "CLR_KB": ("Clear\nstuck keys", "sys"),
    "KB_TEST": ("Layout\ntest", "sys"), "CNT_DUMP": ("Type key\ncounts", "sys"), "CNT_RESET": ("Reset\ncounts", "sys"),
    "KC_VOLU": ("Vol +", "sys"), "KC_VOLD": ("Vol −", "sys"), "KC_MUTE": ("Mute", "sys"),
    "KC_MPLY": ("Play\nPause", "sys"), "KC_MNXT": ("Next", "sys"), "KC_MPRV": ("Prev", "sys"),
    # login macros
    "SECRET1": ("Secret 1", "secret"), "SECRET2": ("Secret 2", "secret"),
    "SECRET3": ("Secret 3", "secret"), "SECRET4": ("Secret 4", "secret"),
}
for i in range(1, 13):
    LBL["KC_F%d" % i] = ("F%d" % i, "sys")
for i in range(10):
    LBL["LGUI(KC_%d)" % i] = ("Win+%d" % i, "sys")
for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ":
    LBL["BE_" + c] = (c, "char")
for d in "0123456789":
    LBL["BE_" + d] = (d, "char")


def parse_layers(src):
    layers = []
    for m in re.finditer(r"\[(_\w+)\]\s*=\s*LAYOUT\((.*?)\n\s*\),", src, re.S):
        name, body = m.group(1), m.group(2)
        desc, lines = "", []
        for ln in body.splitlines():
            st = ln.strip()
            if st.startswith("//"):
                desc = desc or st[2:].strip()
                continue
            lines.append(ln)
        toks = [t.strip() for t in re.split(r",(?![^()]*\))", " ".join(lines)) if t.strip()]
        layers.append((name.lstrip("_"), desc, toks))
    return layers


def label(tok):
    if tok == "_______":
        return ("", "trns")
    if tok == "XXXXXXX":
        return ("", "none")
    return LBL.get(tok, (tok, "sys"))


layers = parse_layers(KEYMAP)
assert layers and all(len(t) == 70 for _, _, t in layers), [(n, len(t)) for n, _, t in layers]
base = layers[0][2]
UNITS_W = max(g["x"] + g.get("w", 1) for g in GEOM)
UNITS_H = max(g["y"] + g.get("h", 1) for g in GEOM)


def key_size_class(lab):
    if len(lab) <= 2 or re.fullmatch(r"F\d+", lab):
        return " big"
    return " sm" if max(len(x) for x in lab.split("\n")) > 7 else ""


def board(toks, is_base, unit, gap, unit_name, show_base_labels):
    out = []
    for i, (g, tok) in enumerate(zip(GEOM, toks)):
        lab, grp = label(tok)
        if grp == "trns" and not is_base and show_base_labels:
            lab = label(base[i])[0]
        out.append('<div class="k %s%s" title="%s" style="left:%.2f%s;top:%.2f%s;width:%.2f%s;height:%.2f%s">%s</div>' % (
            grp, key_size_class(lab) if lab else "", html.escape(tok),
            g["x"] * unit, unit_name, g["y"] * unit, unit_name,
            g.get("w", 1) * unit - gap, unit_name, g.get("h", 1) * unit - gap, unit_name, html.escape(lab)))
    return '<div class="board" style="width:%.2f%s;height:%.2f%s">%s</div>' % (
        UNITS_W * unit, unit_name, UNITS_H * unit, unit_name, "".join(out))


COLOURS = """:root{--bg:#f7f7f5;--fg:#1d1d1b;--mut:#6b6b66;--line:#cfcec7;
--char:#ffffff;--sym:#fcefc7;--mod:#dde3ea;--layer:#a9cdf2;--nav:#cfeccf;--sys:#ebe6f5;--secret:#f8c7c7;--none:#e7e6e1}
@media (prefers-color-scheme:dark){:root{--bg:#161615;--fg:#ececea;--mut:#a3a39c;--line:#3c3c38;
--char:#2b2b29;--sym:#4b4122;--mod:#343a42;--layer:#24527f;--nav:#22472a;--sys:#3a3348;--secret:#6b2a2a;--none:#242422}}
@media print{:root{--bg:#fff;--fg:#000;--mut:#555;--line:#999;
--char:#fff;--sym:#fcefc7;--mod:#dde3ea;--layer:#a9cdf2;--nav:#cfeccf;--sys:#ebe6f5;--secret:#f8c7c7;--none:#eee}}
*{box-sizing:border-box;-webkit-print-color-adjust:exact;print-color-adjust:exact}
body{margin:0;background:var(--bg);color:var(--fg);font-family:system-ui,sans-serif}
.board{position:relative}
.k{position:absolute;border:1px solid var(--line);display:flex;align-items:center;justify-content:center;
text-align:center;white-space:pre-line;overflow:hidden;line-height:1.1}
.k.char{background:var(--char)}.k.sym{background:var(--sym)}.k.mod{background:var(--mod)}.k.layer{background:var(--layer);font-weight:600}
.k.nav{background:var(--nav)}.k.sys{background:var(--sys)}.k.secret{background:var(--secret)}.k.none{background:var(--none)}
.k.trns{background:transparent;border-style:dashed;color:var(--mut);font-style:italic}
.k.big{font-weight:600}
.legend{display:flex;flex-wrap:wrap;color:var(--mut)}
.legend i{display:inline-block;border:1px solid var(--line);vertical-align:-2px}
.legend i.trns{border-style:dashed}"""


def legend(size, gap):
    return '<div class="legend" style="gap:%s">%s</div>' % (gap, "".join(
        '<span><i class="%s" style="width:%s;height:%s;margin-right:4px;background:var(--%s)"></i>%s</span>'
        % (g, size, size, g if g != "trns" else "bg", html.escape(n)) for g, n in GROUPS.items()))


# 1) Screen viewer
U = 56
viewer = []
for name, desc, toks in layers:
    viewer.append('<section><h2>%s</h2><p class="desc">%s</p><div class="scroll">%s</div></section>'
                  % (html.escape(name), html.escape(desc), board(toks, name == "BASE", U, 4, "px", True)))
VIEWER_CSS = COLOURS + """
body{padding:16px;font-size:14px;line-height:1.4}h1{font-size:18px;margin:0 0 4px}h2{font-size:16px;margin:22px 0 2px}
p.s,.desc{margin:0 0 10px;color:var(--mut)}.scroll{overflow-x:auto;padding-bottom:8px}
.k{border-radius:7px;font-size:13px;padding:2px}.k.big{font-size:17px}.k.sm{font-size:10px}
.legend{margin-top:14px;font-size:12px}.legend i{border-radius:4px}"""
page = ('<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">'
        '<title>Redox keymap viewer</title><style>%s</style></head><body><h1>Redox keymap (Colemak-DH on Belgian AZERTY, Windows)</h1>'
        '<p class="s">Dashed keys do the same as on BASE (shown faded). Hover a key for its keycode. '
        'Printable one-page version: keymap_cheatsheet.html</p>%s%s</body></html>'
        % (VIEWER_CSS, legend("14px", "8px 14px"), "".join(viewer)))
(HERE / "keymap_viewer.html").write_text(page, encoding="utf-8")

# 2) One-page cheat sheet (A4 portrait)
UMM = 10.0  # key size in mm
sheet = []
for name, desc, toks in layers:
    hold = {"BASE": "", "SYM": "hold Space (left thumb)", "NAV": "hold Backspace (right thumb)"}.get(name, "")
    sheet.append('<section><h2>%s <span>%s</span></h2>%s</section>'
                 % (html.escape(name), html.escape(hold), board(toks, name == "BASE", UMM, 0.6, "mm", False)))
SHEET_CSS = COLOURS + """
@page{size:A4 portrait;margin:8mm}
body{font-size:7pt;padding:8mm}@media print{body{padding:0}}
h1{font-size:11pt;margin:0 0 1mm}h2{font-size:9pt;margin:3mm 0 1mm}h2 span{font-weight:400;color:var(--mut)}
.k{border-radius:1.5mm;font-size:6pt;padding:0.3mm}.k.big{font-size:9pt}.k.sm{font-size:5pt}
.legend{gap:1mm 4mm;margin-top:3mm;font-size:6.5pt}.legend i{border-radius:1mm}
section{break-inside:avoid}"""
page = ('<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">'
        '<title>Redox cheat sheet</title><style>%s</style></head><body><h1>Redox cheat sheet (Colemak-DH on Belgian AZERTY)</h1>'
        '%s%s</body></html>' % (SHEET_CSS, "".join(sheet), legend("3mm", "1mm 4mm")))
(HERE / "keymap_cheatsheet.html").write_text(page, encoding="utf-8")

print("wrote keymap_viewer.html and keymap_cheatsheet.html:", [n for n, _, _ in layers])
