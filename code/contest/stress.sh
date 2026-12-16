set -e
g++ -std=c++20 -O2 gen.cpp -o gen
g++ -std=c++20 -O2 sol.cpp -o sol
g++ -std=c++20 -O2 brute.cpp -o brute

for ((i = 1; ; i++)); do
  ./gen "$i" > in.txt
  ./sol < in.txt > out_sol.txt
  ./brute < in.txt > out_brute.txt
  if ! diff -w out_sol.txt out_brute.txt > /dev/null; then
    echo "FAIL sul test $i"
    break
  fi
  ((i % 100 == 0)) && echo "OK $i test"
done
