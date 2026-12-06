#!/usr/bin/env bash
# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT
#
# Taken from Beezer (.github/scripts/release-assets.sh).
#
# Builds the release assets of the macOS look from the checked-out commit
# (with the submodule external/NewGUI), reproducibly: every timestamp comes
# from the commit (SOURCE_DATE_EPOCH), the archives are packed in a fixed
# order with fixed owners and modes, and the plugin is built twice at
# different paths and compared before it is packed.
#
#   newgui-macos-liquid-glass-<version>.tar.gz
#       the sources, NewGUI included
#   newgui-macos-liquid-glass-<version>-linux-x86_64.tar.gz
#       the look plugin ngui-look-mac-liquid-glass.so as built by the preset "package"
#       (GCC 13, libstdc++: the build key NewGUI's loader checks), with the
#       licenses
#
# Usage: .github/scripts/release-assets.sh <version> <output directory>
# Needs VCPKG_ROOT, and the compiler in CC/CXX (the release uses gcc-13).

set -euo pipefail

version=$1
out=$(realpath -m "$2")
name="newgui-macos-liquid-glass-$version"
mkdir -p "$out"
export SOURCE_DATE_EPOCH="${SOURCE_DATE_EPOCH:-$(git log -1 --format=%ct)}"

# A tar of the files listed (NUL-separated) on stdin, below <prefix>/, the
# same bytes for the same files: names in order, owner root, modes 644/755,
# the commit's time, gzip without its own name and time.
pack() {
	local prefix=$1 archive=$2
	LC_ALL=C sort -z | tar -c -f - --format=gnu \
		--owner=0 --group=0 --numeric-owner --mode='u+rw,go+r,go-w' \
		--mtime="@$SOURCE_DATE_EPOCH" --transform="s,^,$prefix/," \
		--no-recursion --null --files-from=- \
		| gzip -9n > "$archive"
}

# The sources: every file git knows, the submodule's too
git ls-files -z --recurse-submodules | pack "$name" "$out/$name.tar.gz"

# The plugin: from two copies of the sources at different paths, which must
# give the same bytes (as the job "reproducible" of build.yml checks)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for dir in "$work/a/maclook" "$work/b/other/place/maclook"; do
	mkdir -p "$dir"
	tar -xzf "$out/$name.tar.gz" -C "$dir" --strip-components=1
	(cd "$dir" && cmake --preset package > /dev/null && cmake --build --preset package)
done
cmp "$work/a/maclook/build/package/src/ngui-look-mac-liquid-glass.so" \
	"$work/b/other/place/maclook/build/package/src/ngui-look-mac-liquid-glass.so"

# Beside the plugin: the licenses of everything in it - the look's and
# NewGUI's (the look needs no vcpkg port)
source="$work/a/maclook"
stage="$work/stage"
mkdir -p "$stage/licenses"
cp "$source/build/package/src/ngui-look-mac-liquid-glass.so" "$stage/"
cp "$source/LICENSE" "$stage/licenses/NewGUI-macOS-Liquid-Glass.txt"
cp "$source/external/NewGUI/LICENSE" "$stage/licenses/NewGUI.txt"
# For which applications it fits: NewGUI's loader checks NewGUI's version
# (major.minor) and the compiler, but the plugin runs its own copy of
# NewGUI's code on the application's objects (Canvas, Palette, DrawContext),
# so the application must be built from the same NewGUI commit
# (architecture review 2026-12-06, open question 3).
newgui=$(git -C external/NewGUI rev-parse HEAD)
printf '%s\n' \
	"ngui-look-mac-liquid-glass $version, built with GCC 13 and libstdc++ (x86_64 Linux)" \
	"" \
	"It fits applications built with GCC 13 and libstdc++ from NewGUI commit" \
	"$newgui" \
	"(the submodule external/NewGUI of this release). NewGUI's loader checks only" \
	"NewGUI's version and the compiler; with another NewGUI commit, build the" \
	"plugin from the sources instead (README.md, \"Benutzen\")." \
	> "$stage/README.txt"
(cd "$stage" && find . -mindepth 1 -printf '%P\0') \
	| (cd "$stage" && pack "$name-linux-x86_64" "$out/$name-linux-x86_64.tar.gz")

(cd "$out" && sha256sum "$name.tar.gz" "$name-linux-x86_64.tar.gz")
