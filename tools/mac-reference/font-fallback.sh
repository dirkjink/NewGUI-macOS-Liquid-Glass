#!/bin/sh
# Which fonts macOS takes for characters the bundled fonts lack, and their
# tables (FontFallback.swift); the result goes to
# mac-reference/font-fallback.txt, to be checked in. Only reads.
set -e
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
out="$root/build/mac-reference"
mkdir -p "$out"
swiftc -O -o "$out/font-fallback" "$here/FontFallback.swift"
"$out/font-fallback" | tee "$root/mac-reference/font-fallback.txt"
