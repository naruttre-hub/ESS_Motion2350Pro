"""Audit overload sets and generate compile-only Arduino call probes."""
from collections import Counter, defaultdict
from pathlib import Path
import argparse
import re
from check_api_registry import ROOT, REGISTRY, ROW, DECL, signature, strip_comments, display

EXPECTED = 486
EXPECTED_NAMES = 470
EXPECTED_LEGACY = 25
EXPECTED_OVERLOADS = {
    "ledBlink", "beep", "buzzerTone", "moveForward", "moveForward_time",
    "moveBackward", "moveBackward_time", "servoAttach", "inputWaitActive",
    "inputWaitInactive", "moveUntilBlack", "uartWrite", "spiTransfer", "serialPrint", "serialPrintln",
}
# Typical student expressions, not evaluated at runtime.
EXPR = {
    "int": "100",
    "uint32_t": "1000",
    "bool": "true",
    "MotorChannel": "M1",
    "float": "0.5",
    "size_t": "3",
    "const char*": '"Hello"',
    "const uint8_t*": "static_cast<const uint8_t*>(nullptr)",
    "uint8_t*": "static_cast<uint8_t*>(nullptr)",
}
DEPENDENCIES = [
    "#include <Servo.h>",
    "#include <Wire.h>",
    "#include <SPI.h>",
    "#include <CytronMotorDriver.h>",
    "#include <Adafruit_NeoPixel.h>",
]

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--report", type=Path, required=True)
    parser.add_argument("--sketch-dir", type=Path, required=True)
    args = parser.parse_args()
    registry = REGISTRY.read_text(encoding="utf-8").split("## 15E", 1)[0]
    rows = [(id_, signature(ret, name, params))
            for id_, ret, name, params in ROW.findall(registry)]
    header_text = (ROOT / "src/ESS_Motion2350Pro.h").read_text(encoding="utf-8")
    header = Counter(signature(*parts) for parts in DECL.findall(strip_comments(header_text)))
    expected = Counter(sig for _, sig in rows)
    groups = defaultdict(list)
    for id_, sig in rows:
        groups[sig[1]].append((id_, sig))
    overloaded = {name for name, group in groups.items() if len(group) > 1}
    errors = []
    if len(rows) != EXPECTED or len(groups) != EXPECTED_NAMES:
        errors.append("Unexpected signature/name count")
    if header != expected:
        errors.append("Registry/header mismatch")
    if overloaded != EXPECTED_OVERLOADS or any(len(groups[n]) != (3 if n == 'servoAttach' else 2) for n in overloaded):
        errors.append("Unexpected overload set")
    # Return type alone cannot distinguish overloads.
    parameter_keys = Counter((sig[1], sig[2]) for _, sig in rows)
    errors.extend(f"Duplicate parameter signature: {key}" for key, n in parameter_keys.items() if n != 1)
    errors.extend(f"Unexpected name: {n}" for n in groups
                  if not re.fullmatch(r"[a-z][A-Za-z0-9]*(?:_[A-Za-z0-9]+)*", n))
    # Exact public v0.1.1 interface, retained as a reviewed baseline.
    legacy_text = (ROOT / "tests/fixtures/v0.1.1_public_api.txt").read_text(encoding="utf-8")
    legacy = [signature(*parts) for parts in DECL.findall(legacy_text)]
    if len(legacy) != EXPECTED_LEGACY:
        errors.append("Unexpected legacy baseline count")
    for sig in legacy:
        if header[sig] != 1:
            errors.append("Legacy signature missing: " + display(sig))
    if not re.search(r"enum\s+MotorChannel\s*:\s*uint8_t\s*\{\s*M1\s*,\s*M2\s*,\s*M3\s*,\s*M4\s*\}\s*;", header_text):
        errors.append("MotorChannel enum changed")
    lines = ["# Function names and overload audit", "",
             f"Signatures: {len(rows)}; distinct names: {len(groups)}; overloaded names: {len(overloaded)}",
             f"Legacy signatures retained: {sum(header[s] == 1 for s in legacy)}/{len(legacy)}",
             "", "| Name | Overload signatures |", "|---|---|"]
    for name in sorted(overloaded):
        lines.append(f"| {name} | " + " / ".join(display(sig) for _, sig in groups[name]) + " |")
    lines.extend(["", "## Static issues", ""] + (errors or ["None."]))
    lines.extend(["", "Compiler call probes are a separate gate; this report does not certify runtime behavior."])
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"{len(rows)} signatures, {len(groups)} names, {len(overloaded)} overload groups, {len(legacy)} legacy signatures")
    if errors:
        raise SystemExit("\n".join(errors))
    # Two independent translation units check both include orders. Each
    # expression is unevaluated (decltype), so no device is activated.
    args.sketch_dir.mkdir(parents=True, exist_ok=True)
    (args.sketch_dir / (args.sketch_dir.name + ".ino")).write_text(
        "#include <ESS_Motion2350Pro.h>\nvoid setup() {}\nvoid loop() {}\n", encoding="utf-8")
    for label, includes in [
        ("ess_first", ["#include <ESS_Motion2350Pro.h>"] + DEPENDENCIES),
        ("deps_first", DEPENDENCIES + ["#include <ESS_Motion2350Pro.h>"]),
    ]:
        code = ["#include <Arduino.h>"] + includes + [
            "#include <ESS_Motion2350Pro.h>",
            "#include <type_traits>", "#include <utility>", "",
            'static_assert(M1 == 0 && M2 == 1 && M3 == 2 && M4 == 3, "MotorChannel values");',
        ]
        for name in sorted(groups):
            code.extend([f"#ifdef {name}", f'#error "API macro collision: {name}"', "#endif"])
        for id_, (ret, name, types) in rows:
            typed = ", ".join(f"std::declval<{t}>()" for t in types)
            typical = ", ".join(EXPR[t] for t in types)
            for kind, expr in [("typed", typed), ("typical", typical)]:
                code.append(f'static_assert(std::is_same<decltype({name}({expr})), {ret}>::value, "{id_} {kind}");')
        code.extend([
            'static_assert(std::is_same<decltype(serialPrint(0)), void>::value, "int zero");',
            'static_assert(std::is_same<decltype(serialPrintln(0)), void>::value, "int zero newline");',
            'static_assert(std::is_same<decltype(serialPrint(nullptr)), void>::value, "null string");',
            'static_assert(std::is_same<decltype(serialPrintln(static_cast<int>(0L))), void>::value, "explicit long conversion");',
            'static_assert(std::is_same<decltype(moveForward_time(100, 1000UL)), void>::value, "legacy timed call");',
            'static_assert(std::is_same<decltype(servoAttach(7, 1000, 2000)), void>::value, "servo pulse overload");',
            'static_assert(std::is_same<decltype(inputWaitActive(0, 1000UL)), bool>::value, "timeout overload");',
        ])
        (args.sketch_dir / (label + ".cpp")).write_text("\n".join(code) + "\n", encoding="utf-8")
    print("Generated two include-order probes for every API (typed and typical expressions).")

if __name__ == "__main__":
    main()
