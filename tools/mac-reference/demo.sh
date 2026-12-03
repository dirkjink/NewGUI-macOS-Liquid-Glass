#!/bin/sh
# Builds and starts the window for screenshots by hand (MacReferenceDemo.swift).
# "demo.sh lists" shows the window with tables, outlines and color wells instead.
set -e
here=$(cd "$(dirname "$0")" && pwd)
out=build/mac-reference
mkdir -p "$out"
swiftc -O -o "$out/mac-reference-demo" "$here/MacReferenceDemo.swift"
exec "$out/mac-reference-demo" "$@"
