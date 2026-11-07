#!/usr/bin/env python3
"""Count how often each symbol/letter appears in YOUR files, to tune the layout.

Usage:  python symbol_freq.py <folder> [ext ...]
        python symbol_freq.py C:/work/dbt_project sql py md yml
Only counts; prints percentages of all non-space characters. Nothing is sent anywhere.
"""
import collections
import sys
from pathlib import Path

root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(".")
exts = {"." + e.lstrip(".").lower() for e in sys.argv[2:]} or {".sql", ".py", ".md", ".txt", ".yml", ".yaml", ".json", ".js"}
cnt = collections.Counter()
files = 0
for p in root.rglob("*"):
    if p.is_file() and p.suffix.lower() in exts and ".git" not in p.parts and "node_modules" not in p.parts:
        try:
            text = p.read_text(encoding="utf-8", errors="ignore")
        except OSError:
            continue
        files += 1
        cnt.update(c for c in text if not c.isspace())
total = sum(cnt.values()) or 1
print(f"{files} files, {total} characters")
for title, pick in (("LETTERS", str.isalpha), ("DIGITS", str.isdigit), ("SYMBOLS", lambda c: not c.isalnum())):
    print(f"\n{title}")
    items = [(c, n) for c, n in cnt.most_common() if pick(c)]
    for c, n in items[:40]:
        print(f"  {c!r:6} {100 * n / total:6.2f}%")
