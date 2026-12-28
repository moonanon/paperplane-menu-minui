#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Run from PaperPlane's Ports list by "Install MinUI Style.sh" and "Remove MinUI Style.sh", as root. PaperPlane has its
# own switch for running a menu from the card, pp_dev=1 on the kernel's command line: "install" copies the menu and the
# theme to the system card and turns it on, "remove" turns it off. Both count from the next start.
# Output: PaperPlane/logs/ports. Exit 127 is what makes PaperPlane show an error.
here=$(cd "$(dirname "$0")" && pwd)
root=${MINUI_TEST_ROOT:-}
conf=$root/boot/extlinux/extlinux.conf
pp=$root/mnt/games/PaperPlane

fail() { echo "FAILED: $*"; exit 127; }

switch() { # on|off
	[ "$(grep -c '^  APPEND ' "$conf")" = 1 ] || fail "$conf is not as expected; nothing changed"
	mount -o remount,rw "$root/" || fail "the system partition can't be written"
	trap 'sync; mount -o remount,ro "$root/"' EXIT
	[ -e "$conf.orig" ] || cp -p "$conf" "$conf.orig" || fail "no backup of the startup file; nothing changed"
	sed 's/ pp_dev=1//' "$conf" >"$conf.new" || fail "startup file not written"
	[ "$1" = off ] || sed -i '/^  APPEND /s/$/ pp_dev=1/' "$conf.new" || fail "startup file not written"
	[ "$(wc -l <"$conf.new")" = "$(wc -l <"$conf")" ] || { rm -f "$conf.new"; fail "the new startup file came out short; nothing changed"; }
	sync
	mv "$conf.new" "$conf" || fail "startup file not replaced"
}

case ${1:-} in
install)
	grep -q 'allwinner,sun50i-h700' "$root/proc/device-tree/compatible" || fail "this menu is for H700 devices only"
	grep -qx 'VERSION=0.2.0' "$root/etc/paperplane-release" || fail "this menu is for PaperPlane v0.2.0 only"
	(cd "$here" && sha256sum -c pp-menu.sha256) || fail "pp-menu is missing or damaged: copy the files to the card again"
	mkdir -p "$pp/dev" "$pp/themes/minui-style" || fail "no folder on the system card"
	cp "$here/theme/theme.txt" "$pp/themes/minui-style/theme.txt" || fail "theme not copied"
	cp "$here/pp-menu" "$pp/dev/pp-menu.new" && sync && cmp "$here/pp-menu" "$pp/dev/pp-menu.new" ||
		{ rm -f "$pp/dev/pp-menu.new"; fail "menu not copied: is the system card full?"; }
	mv "$pp/dev/pp-menu.new" "$pp/dev/pp-menu" || fail "menu not replaced"
	switch on
	echo "Installed. Restart, then choose Settings > Appearance > Theme > MinUI Style."
	;;
remove)
	switch off
	rm -f "$pp/dev/pp-menu"
	echo "Removed. Restart for PaperPlane's own menu."
	;;
*) fail "usage: setup.sh install|remove" ;;
esac
