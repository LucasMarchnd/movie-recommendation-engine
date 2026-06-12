a=$(wc -l src/*.c src/include/*.h src/tests/*.c | tail -n -1 | cut -f 2 -d" ")
echo "Il y a" $a "lignes de code dans ce projet !"
