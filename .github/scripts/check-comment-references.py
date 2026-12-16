#!/usr/bin/env python3
# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT
"""Check that the references in the look's comments still resolve.

The comments at the measured constants name where a value comes from: a
reference image (mac-reference/...png), a document (docs/...md) and its
section, or a section of NewGUI's specification. They are prose, so nothing
else notices when an image is renamed or a document is renumbered (comment
audit of 2026-12-06, finding 9). This check reads the comments of the C++
files of the package libmaclook/ (without its tests) and reports:

  - a file name or pattern (*.png, *.md, *.txt, with * and {a,b}) that
    matches no file below the repository, mac-reference/,
    mac-reference/screenshots/ or docs/;
  - "docs/mac-look-measurements.md section N" without a heading "## N." there;
  - "specification 18.x" without a heading "### 18.x" in NewGUI's
    specification;
  - "section N" that names no document.

It only reads, it changes nothing.

Usage: python3 .github/scripts/check-comment-references.py
Exits with 1 and lists file:line: problem for each finding.
"""

import glob
import itertools
import re
import subprocess
import sys

BASES = ["", "mac-reference/", "mac-reference/screenshots/", "docs/"]
MEASUREMENTS = "docs/mac-look-measurements.md"
SPECIFICATION = "external/NewGUI/docs/canvas-core-profile-specification.md"
FILE = re.compile(r"[\w./{}*,\-]+\.(?:png|md|txt)\b")


def comment_blocks(path):
    """The comments of \a path as blocks of consecutive comment lines: each
    block's text, its lines joined with a space (a hyphen at a line's end
    joins without one, for a name broken over two lines), and the offset
    and number of each line in it."""
    lines = open(path, encoding="utf-8").read().split("\n")
    blocks = []
    text, starts = "", []
    in_block = False
    for number, line in enumerate(lines, start=1):
        stripped = line.strip()
        part = None
        if in_block:
            part = stripped.lstrip("*").strip()
            in_block = "*/" not in stripped
        elif "/*" in stripped:
            part = stripped.split("/*", 1)[1].lstrip("!<").strip()
            in_block = "*/" not in stripped
        elif "//" in line:
            part = line.split("//", 1)[1].strip()
        if part is None:
            if text:
                blocks.append((text, starts))
            text, starts = "", []
            continue
        part = part.replace("*/", "").strip()
        if text and not re.search(r"[\w.]-$", text):
            text += " "
        starts.append((len(text), number))
        text += part
    if text:
        blocks.append((text, starts))
    return blocks


def line_of(starts, offset):
    number = starts[0][1]
    for start, line in starts:
        if start <= offset:
            number = line
    return number


def expand(pattern):
    match = re.search(r"\{([^}]*)\}", pattern)
    if not match:
        return [pattern]
    return list(itertools.chain.from_iterable(
        expand(pattern[:match.start()] + alternative + pattern[match.end():])
        for alternative in match.group(1).split(",")))


def resolves(name):
    return any(glob.glob(base + candidate) for candidate in expand(name) for base in BASES)


def headings(path, level):
    found = set()
    for line in open(path, encoding="utf-8"):
        match = re.match(r"^" + "#" * level + r" (\d+(?:\.\d+)?)[. ]", line)
        if match:
            found.add(match.group(1))
    return found


def main():
    sections = headings(MEASUREMENTS, 2)
    specification = headings(SPECIFICATION, 3)
    files = subprocess.run(["git", "ls-files", "--", ":(glob)libmaclook/libmaclook/**"],
        check=True, capture_output=True, text=True).stdout.split()
    files = [path for path in files
             if path.endswith((".hpp", ".cpp", ".mm")) and not path.endswith(".fuzz.cpp")]
    problems = []
    checked = 0
    for path in files:
        for text, starts in comment_blocks(path):
            def report(offset, message):
                problems.append(f"{path}:{line_of(starts, offset)}: {message}")
            for match in FILE.finditer(text):
                name = match.group(0).strip("(,")
                if name.startswith("-"):
                    continue
                checked += 1
                if not resolves(name):
                    report(match.start(), f"no file matches {name}")
            for match in re.finditer(r"mac-look-measurements\.md,? sections? (\d+)(?: and (\d+))?",
                    text):
                for section in filter(None, match.groups()):
                    checked += 1
                    if section not in sections:
                        report(match.start(), f"{MEASUREMENTS} has no section {section}")
            for match in re.finditer(r"specification,? (18\.\d+)", text):
                checked += 1
                if match.group(1) not in specification:
                    report(match.start(), f"NewGUI's specification has no section "
                        f"{match.group(1)}")
            for match in re.finditer(r"\bsections? \d+", text):
                if not re.search(r"(\.md|specification),? $", text[:match.start()]):
                    report(match.start(), f"\"{match.group(0)}\" names no document")
    for problem in problems:
        print(problem)
    print(f"{len(files)} files, {checked} references checked, {len(problems)} problem(s)")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
