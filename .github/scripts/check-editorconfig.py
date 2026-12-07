#!/usr/bin/env python3
# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT
"""Check the look's C++ sources against the rules of .editorconfig.

The section [*.{c,cc,cpp,cxx,h,hh,hpp,hxx,inl,m,mm,hpp.in,h.in}] asks for tabs of width 4
and at most 100 columns, the section [*] for LF line ends, a final newline
and no trailing whitespace. Editors honor these only while one types; this
check finds what slipped through (the code-style analysis of 2026-12-06,
finding 11: three lines over 100 columns had reached main). It only reads,
it changes nothing.

Checked are the C++ files git tracks in the package libmaclook/; the
copies of NewGUI's tools (tools/hey, tools/replay) are outside the build and
stay as NewGUI has them.

Usage: python3 .github/scripts/check-editorconfig.py
Exits with 1 and lists file:line: problem for each finding.
"""

import subprocess
import sys

MAX_COLUMNS = 100
TAB_WIDTH = 4
PATTERNS = [
    f"libmaclook/**/*.{ext}"
    for ext in ("c", "cc", "cpp", "cxx", "h", "hh", "hpp", "hxx", "inl", "m", "mm",
                "hpp.in", "h.in")
]


def tracked_files():
    output = subprocess.run(
        ["git", "ls-files", "--", *(f":(glob){pattern}" for pattern in PATTERNS)],
        check=True, capture_output=True, text=True).stdout
    return [path for path in output.splitlines() if path]


def check(path):
    problems = []
    with open(path, "rb") as file:
        data = file.read()
    if data and not data.endswith(b"\n"):
        problems.append((0, "no newline at the end of the file"))
    for number, raw in enumerate(data.split(b"\n"), start=1):
        if raw.endswith(b"\r"):
            problems.append((number, "CRLF line end"))
            raw = raw[:-1]
        line = raw.decode("utf-8", errors="replace")
        if line != line.rstrip():
            problems.append((number, "trailing whitespace"))
        width = len(line.expandtabs(TAB_WIDTH))
        if width > MAX_COLUMNS:
            problems.append((number, f"{width} columns, at most {MAX_COLUMNS}"))
    return problems


def main():
    found = 0
    files = tracked_files()
    for path in files:
        for number, problem in check(path):
            print(f"{path}:{number}: {problem}")
            found += 1
    print(f"{len(files)} files checked, {found} problem(s)")
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
