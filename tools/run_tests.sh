#!/usr/bin/env bash
set -euo pipefail

root_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")"/.. && pwd)"
cd "$root_dir"

mkdir -p build
echo "[build] compiling tests..."
# 排除 src/main.c，避免与 CuTest 的 main 冲突
src_list=$(ls src/*.c | grep -v '/main.c$')
gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c ${src_list} Cutest/CuTest.c -o build/tests
echo "[run] build/tests"
./build/tests
