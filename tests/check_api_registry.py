"""Check v0.2.0 registry, declarations and source definitions; generate a link probe."""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
REGISTRY = ROOT / "docs/ESS_Motion2350Pro_API_Registry.md"
EXPECTED = 486
ROW = re.compile(r"^\| ([\w-]+) \| "+chr(96)+r"([^"+chr(96)+r"(]+?) (\w+)\(([^)]*)\)"+chr(96), re.M)
DECL = re.compile(r"^([A-Za-z][A-Za-z0-9_ *&]*?)\s+(\w+)\s*\(([^)]*)\)\s*;", re.M)
DEF = re.compile(r"^([A-Za-z][A-Za-z0-9_ *&]*?)\s+(\w+)\s*\(([^)]*)\)\s*\{", re.M)

def strip_comments(text):
    return re.sub(r"//[^\n]*", "", re.sub(r"/\*[\s\S]*?\*/", "", text))

def normalize_type(value):
    return re.sub(r"\s*([*&])\s*", r"\1", " ".join(value.split()))

def signature(ret, name, args):
    types = []
    for arg in args.split(","):
        arg = arg.strip()
        if not arg or arg == "void":
            continue
        match = re.search(r"\b[A-Za-z_]\w*$", arg)
        if not match or not arg[:match.start()].strip():
            raise ValueError("Expected named parameter: " + arg)
        types.append(normalize_type(arg[:match.start()]))
    return normalize_type(ret), name, tuple(types)

def display(sig):
    ret, name, types = sig
    return f"{ret} {name}({', '.join(types)})"

def audit(report, sketch):
    text = REGISTRY.read_text(encoding="utf-8")
    boundary = text.index("## 15E")
    rows = [(id_, signature(ret, name, args))
            for id_, ret, name, args in ROW.findall(text[:boundary])]
    future = ROW.findall(text[boundary:])
    expected = Counter(sig for _, sig in rows)
    header = Counter(signature(*x) for x in DECL.findall(
        strip_comments((ROOT / "src/ESS_Motion2350Pro.h").read_text(encoding="utf-8"))))
    definitions = defaultdict(list)
    sources = sorted((ROOT / "src").glob("*.cpp"))
    for file in sources:
        for match in DEF.finditer(strip_comments(file.read_text(encoding="utf-8"))):
            sig = signature(*match.groups())
            definitions[sig].append(file.name)
    errors = []
    if len(rows) != EXPECTED or len(future) != 92:
        errors.append(f"Unexpected registry size: {len(rows)} current, {len(future)} future")
    if len({id_ for id_, _ in rows}) != len(rows):
        errors.append("Duplicate registry IDs")
    for sig, count in expected.items():
        if count != 1:
            errors.append("Duplicate registry signature: " + display(sig))
        if header[sig] != 1:
            errors.append(f"Header count {header[sig]}: {display(sig)}")
        if len(definitions[sig]) != 1:
            errors.append(f"Definition count {len(definitions[sig])}: {display(sig)}")
    for sig in header.keys() - expected.keys():
        errors.append("Extra declaration: " + display(sig))
    matched = sum(len(definitions[sig]) == 1 for _, sig in rows)
    lines = [
        "# API source audit",
        "",
        f"Registry: {len(rows)}; Header: {sum(header.values())}; "
        f"Matching definitions: {matched}; Source files: {len(sources)}",
        f"Future v0.3.0 entries excluded: {len(future)}",
        "",
        "Static signature scan only; compiler/linker and behavioral validation are separate.",
        "",
        "| ID | Signature | Definition | Result |",
        "|---|---|---|---|",
    ]
    for id_, sig in rows:
        locations = definitions[sig]
        ok = expected[sig] == header[sig] == len(locations) == 1
        lines.append(f"| {id_} | {display(sig)} | {', '.join(locations) or '-'} | {'PASS' if ok else 'FAIL'} |")
    lines.extend(["", "## Issues", ""] + (errors or ["None in the static signature scan."]))
    report.parent.mkdir(parents=True, exist_ok=True)
    report.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Registry: {len(rows)}, header: {sum(header.values())}, definitions: {matched}, source files: {len(sources)}")
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    # Address each precise overload with a volatile pointer. All pointers are
    # read from setup, so the linker cannot discard their relocations as unused.
    # No library function is called by this compile-only sketch.
    code = ["#include <ESS_Motion2350Pro.h>", ""]
    for i, (_, (ret, name, types)) in enumerate(rows):
        code.append(f"using Api{i} = {ret} (*)({', '.join(types)});")
        code.append(f"static Api{i} volatile ref{i} = static_cast<Api{i}>(&{name});")
    code.extend(["", "void setup() {", "  bool ok = true;"])
    for i in range(len(rows)):
        code.append(f"  ok &= (ref{i} != nullptr);")
    code.extend(["  if (!ok) { for (;;) {} }", "}", "void loop() {}", ""])
    sketch.parent.mkdir(parents=True, exist_ok=True)
    sketch.write_text("\n".join(code), encoding="utf-8")
    print("Generated compile-only link probe for all 486 signatures.")
    return 0

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--report", type=Path, required=True)
    parser.add_argument("--sketch", type=Path, required=True)
    args = parser.parse_args()
    sys.exit(audit(args.report, args.sketch))
