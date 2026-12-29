#!/bin/sh
# Reproduce the #931 census package.
#   ./run.sh           validation + second-implementation checks (minutes)
#   ./run.sh main      also rerun the main census L=30..100, N=10^7
#                      (710M windows, ~11 GB of temporary bucket files,
#                       checkpointed per length; resumable by rerunning)
set -e
cd "$(dirname "$0")"
g++ -O3 -o census931 src/census931.cpp

# Validation: L=3..29, N=10^6 must reproduce the published 288 pairs.
rm -rf work_val
nice -n 10 ./census931 gen 1000000 3 29 work_val
nice -n 10 ./census931 sort work_val_candidates.txt work_val
sort -n work_val_candidates.txt > work_val_sorted.txt
sort -n data/validation_candidates_L3-29_N1e6.txt > work_val_expected.txt
diff work_val_sorted.txt work_val_expected.txt
echo "validation census matches published frontier (288 pairs)"

# Independent second implementation (pure Python).
nice -n 10 python3 src/brute.py tiny > work_tiny_py.txt
rm -rf work_tiny
nice -n 10 ./census931 gen 300 3 12 work_tiny > /dev/null
nice -n 10 ./census931 sort work_tiny_candidates.txt work_tiny
sort -n work_tiny_candidates.txt > work_tiny_cpp.txt
sort -n work_tiny_py.txt > work_tiny_py_sorted.txt
diff work_tiny_cpp.txt work_tiny_py_sorted.txt
echo "tiny direct-definition check matches (195 pairs)"

nice -n 10 python3 src/brute.py slide 20000 30 100 > work_slide_long.txt
test ! -s work_slide_long.txt
echo "second implementation: no pairs L=30..100, N=20000"

if [ "$1" = "main" ]; then
  nice -n 10 ./census931 gen 10000000 30 65 work_main_a &
  nice -n 10 ./census931 gen 10000000 66 100 work_main_b &
  wait
  nice -n 10 ./census931 sort work_main_candidates.txt work_main_a work_main_b
  sort -n work_main_candidates.txt > work_main_sorted.txt
  sort -n data/candidates_L30-100_N1e7.txt > work_main_expected.txt
  diff work_main_sorted.txt work_main_expected.txt
  echo "main census matches packaged candidates"
fi

nice -n 10 python3 src/verify.py
echo "ALL REPRODUCTION CHECKS PASSED"
