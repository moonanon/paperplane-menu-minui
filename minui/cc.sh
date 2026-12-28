#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# gcc for "make device" (minui/build.sh), whose one command names every source: compiles them side by side, then links
# them in the same order. Usage: make device CC="sh minui/cc.sh"
set -eu
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
out='' n=1000 i=$#
while [ "$i" -gt 0 ]; do
	a=$1; shift; i=$((i - 1))
	case $a in
	-o) out=$1; shift; i=$((i - 1)) ;;
	*.c) n=$((n + 1)); echo "$d/$n.o $a" >>"$d/list" ;;
	*) set -- "$@" "$a" ;;
	esac
done
xargs -P "$(nproc)" -n 2 gcc "$@" -c -o <"$d/list"
gcc -o "$out" "$d"/*.o "$@"
