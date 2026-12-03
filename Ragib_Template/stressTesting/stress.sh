# ./stress.sh [loops] [compile 0/1]   needs gen.cpp solution.cpp brute.cpp
loop=${1:-1000}; comp=${2:-1}
if [ "$comp" -eq 1 ]; then g++ gen.cpp -o gen; g++ solution.cpp -o solution; g++ brute.cpp -o brute; fi
for ((i=1; i<=loop; i++)); do
  ./gen > in.txt; ./solution < in.txt > out1.txt; ./brute < in.txt > out2.txt
  if ! diff -w out1.txt out2.txt > /dev/null; then
    echo "Mismatch on test $i"; cat in.txt; echo "--- got"; cat out1.txt; echo "--- expected"; cat out2.txt; exit 1
  fi
done
echo "All tests passed!"
