#!/usr/bin/env bash
# Jalankan semua test: bandingkan output program dengan file .exp
# Pemakaian: ./tests/run.sh
set -u
cd "$(dirname "$0")"

g++ -std=c++17 -o ../main ../main.cpp || { echo "KOMPILASI GAGAL"; exit 1; }

pass=0
fail=0
for in in *.in; do
  base="${in%.in}"
  ../main < "$in" > "$base.actual" 2>&1
  if diff -u "$base.exp" "$base.actual" > "$base.diff" 2>&1; then
    echo "PASS  $base"
    pass=$((pass + 1))
  else
    echo "FAIL  $base  (lihat $base.diff)"
    fail=$((fail + 1))
  fi
done

echo "------------------------------------"
echo "PASS: $pass  FAIL: $fail  (dari $((pass + fail)) test)"
[ "$fail" -eq 0 ] || exit 1
