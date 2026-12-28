#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Builds out/device-h700/pp-menu, for 64-bit ARM, with docker or podman (on a PC they need arm64 emulation:
# qemu-user-static). Usage: sh minui/build.sh
set -eu
cd "$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)"
engine=$(command -v docker || command -v podman) || { echo "docker or podman is needed" >&2; exit 1; }
mkdir -p out
cc -O1 -w -Ithird_party/stb -o out/genfont minui/font/genfont.c -lm
out/genfont minui/font/BPreplayBold.otf >src/core/mui_font.h
# THEMEC_ID: the theme converter on the device is v0.2.0's own, and the menu must name that one.
"$engine" run --rm --name pp-minui-build --platform linux/arm64 -v "$PWD":/w:z -w /w alpine:3.21 sh -c \
	'apk add -q --no-progress gcc musl-dev linux-headers make &&
	 make device CC="sh minui/cc.sh" PLATFORM=h700 THEMEC_ID=2018655454-1182780 PP_VERSION='"$(git describe --always --dirty --exclude='*' --abbrev=12)"' &&
	 chown -R '"$(id -u):$(id -g)"' out/device-h700'
sha256sum out/device-h700/pp-menu
