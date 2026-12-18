#!/bin/bash
set -euo pipefail
if [ "$(id -u)" = 0 ]; then echo "Run as a regular user"; exit 1; fi
bin=$(realpath "$1")
base=$(dirname "$(realpath "$0")")
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
cd "$tmp"
sh "$base/make_testdata.sh"
actual=$("$bin" testdata)
echo "$actual"
check(){ grep -Fxq "$1" <<<"$actual"; }
for f in clean.txt random.bin empty.bin partial.bin; do check "[clean] testdata/$f"; done
check '[DETECTED] testdata/exact.bin (offset 0x0)'
check '[DETECTED] testdata/infected.bin (offset 0x1388)'
check '[DETECTED] testdata/tricky.bin (offset 0x4)'
check '[error] testdata/noaccess.bin'
check 'Infected files: 3'
[[ $(wc -l <<<"$actual") == 9 ]]
"$bin" testdata/sub/hidden.bin | grep -Fx '[DETECTED] testdata/sub/hidden.bin (offset 0x0)'
"$bin" testdata/infected.bin | grep -Fx '[DETECTED] testdata/infected.bin (offset 0x1388)'
for pair in testdata/partial.bin:0 testdata/exact.bin:1 extra/multi.bin:3; do
    "$bin" --count "${pair%:*}" | grep -Fx "Occurrences: ${pair#*:}"
done
if "$bin" missing 2>/dev/null; then exit 1; fi
echo 'PASS variant 1'
