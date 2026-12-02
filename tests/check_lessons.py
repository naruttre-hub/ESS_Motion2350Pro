"""Audit lesson declarations against the Phase 0 API. Run with Python 3."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
registry = (ROOT / "docs/ESS_Motion2350Pro_API_Registry.md").read_text()
api = {}
for row in registry.splitlines():
    match = re.match(r"\| ([\w-]+) \| `(.+?) (\w+)\(([^)]*)\)`", row)
    if match:
        key, _, name, args = match.groups()
        types = tuple(arg.strip().rsplit(" ", 1)[0] for arg in args.split(",") if arg.strip())
        assert (name, types) not in api, key
        api[name, types] = key
assert len(api) == 575
files = sorted((ROOT / "lessons").glob("*/*.ino"))
assert len(files) == 13
print("| สเก็ตช์ | ฟังก์ชันที่ตรงกับทะเบียน | ชื่อตัวแปรตรงกับช่องขับ |")
print("|---|---|---|")
for file in files:
    code = file.read_text()
    hits = []
    for name, args in re.findall(r"^(?:void|bool|int) (\w+)\(([^)]*)\)\s*\{", code, re.M):
        types = tuple(arg.strip().rsplit(" ", 1)[0] for arg in args.split(",") if arg.strip())
        if (name, types) in api:
            hits.append(api[name, types] + " " + name)
    channels = re.findall(r"^CytronMD (M[1-4])\(", code, re.M)
    print(f"| {file.stem} | {', '.join(hits) or '—'} | {', '.join(channels) or '—'} |")
