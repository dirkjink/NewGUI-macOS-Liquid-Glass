#!/bin/sh
# Builds and runs the reference programs with the Command Line Tools (no Xcode):
# MacReference.swift (controls) and MacReferenceWindow.swift (window frame,
# scroll bars, menu).
set -e
here=$(cd "$(dirname "$0")" && pwd)
out=${1:-build/mac-reference}
mkdir -p "$out"
swiftc -O -o "$out/mac-reference" "$here/MacReference.swift"
swiftc -O -o "$out/mac-reference-window" "$here/MacReferenceWindow.swift"
"$out/mac-reference" "$out"
"$out/mac-reference-window" "$out"
