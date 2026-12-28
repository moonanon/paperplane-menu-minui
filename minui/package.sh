#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# After build.sh: packs the menu, the theme and the installer as out/minui-style.zip. Usage: sh minui/package.sh
set -eu
cd "$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)"
rm -rf out/package out/minui-style.zip
mkdir -p out/package/Roms/ports
cp -r minui/ports/. out/package/Roms/ports/
d=out/package/Roms/ports/minui-style
mkdir "$d/theme"
cp minui/theme/minui-style/theme.txt "$d/theme/"
cp out/device-h700/pp-menu "$d/"
cp LICENSE "$d/LICENSE.txt"
cp minui/font/OFL-BPreplay.txt THIRD_PARTY.md "$d/"
(cd "$d" && sha256sum pp-menu >pp-menu.sha256)
(cd out/package && zip -qrX ../minui-style.zip Roms)
unzip -l out/minui-style.zip
