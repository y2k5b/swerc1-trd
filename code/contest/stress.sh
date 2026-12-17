#!/usr/bin/env bash
set -euo pipefail
g++ -std=c++20 -O2 -Wall -Wextra gen.cpp -o gen
g++ -std=c++20 -O2 -Wall -Wextra sol.cpp -o sol
# Per UB/RTE: aggiungi -fsanitize=address,undefined a sol
g++ -std=c++20 -O2 -Wall -Wextra brute.cpp -o brute
TCMD=$(command -v timeout >/dev/null && echo "timeout 2s" || true)

for ((i = 1; ; i++)); do
  ./gen "$i" > in.txt
  rc=0; $TCMD ./sol < in.txt > out_sol.txt || rc=$?
  if ((rc != 0)); then
    echo "RTE/TLE sol su test $i (exit $rc)" >&2; exit 1
  fi
  rc=0; $TCMD ./brute < in.txt > out_brute.txt || rc=$?
  if ((rc != 0)); then
    echo "RTE/TLE brute su test $i (exit $rc)" >&2; exit 1
  fi
  if ! diff -bB -u out_brute.txt out_sol.txt > diff.txt; then
    echo "WA su test $i (vedi in.txt e diff.txt)" >&2
    head -n 20 diff.txt; exit 1
  fi
  if ((i % 100 == 0)); then echo "OK $i test"; fi
done
# Risposte multiple (checker): sostituisci il blocco diff con:
# ./checker in.txt out_sol.txt out_brute.txt || { echo "WA $i"; exit 1; }
