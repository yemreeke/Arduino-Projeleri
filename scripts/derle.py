#!/usr/bin/env python3
"""Depodaki kodları derler / compiles every sketch in the repository.

  python3 scripts/derle.py arduino            # bir klasör / one folder
  python3 scripts/derle.py arduino esp32 ...  # birden çok / several
  python3 scripts/derle.py --degisen a.ino    # yalnız verilen dosyaların projeleri / only projects of the given files

.ino dosyaları arduino-cli ile derlenir, .py dosyalarının söz dizimi denetlenir.
.ino files are compiled with arduino-cli, .py files get a syntax check.
"""
import ast
import os
import pathlib
import re
import subprocess
import sys

KOK = pathlib.Path(__file__).resolve().parent.parent
KART = {
    "arduino": "arduino:avr:uno",
    "esp32": "esp32:esp32:esp32",
    "esp8266": "esp8266:esp8266:nodemcuv2",
    "pico": "rp2040:rp2040:rpipicow",
    "mbot": "arduino:avr:uno",
    "deneyap": "esp32:esp32:deneyapkart",
}
PY = ["pico", "microbit"]


def fqbn(ino):
    # Klavye projeleri USB HID ister / keyboard sketches need native USB
    if re.search(r"#include\s*[<\"]Keyboard\.h", ino.read_text()):
        return "arduino:avr:leonardo"
    return KART[ino.relative_to(KOK).parts[0]]


def derle(ino):
    r = subprocess.run(["arduino-cli", "compile", "--warnings", "none", "-b", fqbn(ino), str(ino.parent)],
                       capture_output=True, text=True)
    return None if r.returncode == 0 else (r.stderr or r.stdout)


def sozdizimi(py):
    try:
        ast.parse(py.read_text(), str(py))
    except SyntaxError as e:
        return str(e)


def main():
    arg = sys.argv[1:]
    if arg[:1] == ["--degisen"]:
        dosyalar = [KOK / a for a in arg[1:]]
    else:
        dosyalar = [p for k in arg for p in sorted((KOK / k).rglob("*")) if p.suffix in (".ino", ".py")]
    hatali = 0
    say = 0
    for p in dosyalar:
        ust = p.relative_to(KOK).parts[0]
        if p.suffix == ".ino" and ust in KART:
            hata = derle(p)
        elif p.suffix == ".py" and ust in PY:
            hata = sozdizimi(p)
        else:
            continue
        say += 1
        hatali += bool(hata)
        print(("HATA " if hata else "ok   ") + str(p.relative_to(KOK)), flush=True)
        if hata:
            satir = [s for s in hata.splitlines() if "error" in s.lower()][:6] or hata.splitlines()[-6:]
            print("\n".join("     " + s for s in satir), flush=True)
            if os.environ.get("GITHUB_ACTIONS"):
                print(f"::error file={p.relative_to(KOK)}::{satir[0]}")
    print(f"{say} dosya, {hatali} hata / {say} files, {hatali} errors")
    sys.exit(bool(hatali) or not say)


if __name__ == "__main__":
    main()
