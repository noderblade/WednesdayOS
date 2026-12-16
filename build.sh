#!/bin/sh
set -eu
cd "$(dirname "$0")"
: "${ZIG:=zig}"
"$ZIG" cc -target wasm32-freestanding -std=c11 -Oz -g0 -Wall -Wextra -Werror \
    -nostdlib -fno-builtin -c os.c -o os.o
"$ZIG" wasm-ld --no-entry --export-memory --allow-undefined -z stack-size=131072 --strip-all -o dist/os.wasm os.o
rm -f os.o
node test.mjs
python3 bundle.py
