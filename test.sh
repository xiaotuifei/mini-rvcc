#!/usr/bin/env bash
set -euo pipefail

assert() {
    local expected="$1"
    local input="$2"

    ./build/rvcc "$input" > tmp.s
    riscv64-linux-gnu-gcc -static tmp.s -o tmp
    set +e
    qemu-riscv64 ./tmp
    local actual=$?
    set -e

    if [ "$actual" -eq "$expected" ]; then
        echo "[PASS] $input => $actual"
    else
        echo "[FAIL] $input => expected $expected, got $actual"
        exit 1
    fi
}

assert 0   "0"
assert 42  "42"
assert 21  "5 + 20 - 4"
assert 7   "1 + 2 * 3"
assert 9   "(1 + 2) * 3"
assert 47  "5 + 6 * 7"
assert 15  "5 * (9 - 6)"
assert 4   "(3 + 5) / 2"
assert 10  "-10 + 20"
assert 10  "- -10"
assert 15  "-3 * -5"
assert 2   "+5 - +3"
assert 2   "5 % 3"
assert 8  "1-3+10"
assert 8  "(-5 % -3) + 10"
assert 2 "25 % 10 % 3"
assert 13 "10 + 7 % 4"

echo "All tests passed!"