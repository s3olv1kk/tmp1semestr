#!/bin/sh
set -eu
SIG='\312\376\272\276\000\001'
mkdir -p testdata/sub extra
if [ -f testdata/noaccess.bin ]; then chmod 600 testdata/noaccess.bin; fi
printf 'Hello, world!\n' > testdata/clean.txt
head -c 10000 /dev/urandom > testdata/random.bin
: > testdata/empty.bin
printf '\312\376\272\276\000' > testdata/partial.bin
printf "$SIG" > testdata/exact.bin
{ head -c 5000 /dev/zero; printf "$SIG"; head -c 100 /dev/zero; } > testdata/infected.bin
printf "xx\312\376$SIG" > testdata/tricky.bin
printf "$SIG" > testdata/noaccess.bin
chmod 000 testdata/noaccess.bin
printf "$SIG" > testdata/sub/hidden.bin
printf "$SIG$SIG--$SIG" > extra/multi.bin
echo "Test data created in ./testdata"
