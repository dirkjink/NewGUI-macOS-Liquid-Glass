#!/bin/sh
# Builds and starts the window for screenshots by hand (MacReferenceDemo.swift).
set -e
here=$(cd "$(dirname "$0")" && pwd)
out=${1:-build/mac-reference}
mkdir -p "$out"
swiftc -O -o "$out/mac-reference-demo" "$here/MacReferenceDemo.swift"
exec "$out/mac-reference-demo"
