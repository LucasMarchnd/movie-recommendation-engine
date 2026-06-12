prog: main.o Customer.o Movie.o Parser.o Binary.o Recommandation.o filtre.o Input.o Statistique.o
	gcc -Wall -Wextra -Werror -pedantic -pedantic-errors -o bin/prog objs/main.o objs/Customer.o objs/Movie.o objs/Parser.o objs/Binary.o objs/Recommandation.o objs/filtre.o objs/Input.o objs/Statistique.o -lm
testValgrind:main.o Customer.o Movie.o Parser.o Binary.o Recommandation.o filtre.o Input.o Statistique.o
	gcc -Wall -Wextra -pedantic -o bin/testValgrind main.c Customer.c Movie.c Parser.c Binary.c Recommandation.c filtre.c Input.c Statistique.c -lm
	valgrind bin/testValgrind -t -s 10 -o "Fichier" -f "../../output/statistics" -b -c 2084362,2029786,2161899,2484791 -l 2003-12-31 -e 203
	valgrind bin/testValgrind -t -r 1,10,100,1000 -n 10
	valgrind bin/testValgrind -t -r "../examples/film_likes.txt" -n 10


main.o:main.c
	gcc -o objs/main.o -c main.c
Customer.o:Customer.c
	gcc -o objs/Customer.o -c Customer.c
Movie.o:Movie.c
	gcc -o objs/Movie.o -c Movie.c
Parser.o:Parser.c
	gcc -o objs/Parser.o -c Parser.c
Binary.o:Binary.c
	gcc -o objs/Binary.o -c Binary.c
Recommandation.o:Recommandation.c
	gcc -o objs/Recommandation.o -c Recommandation.c
filtre.o:filtre.c
	gcc -o objs/filtre.o -c filtre.c
Input.o:Input.c
	gcc -o objs/Input.o -c Input.c
Statistique.o:Statistique.c
	gcc -o objs/Statistique.o -c Statistique.c

clean:
	rm -f objs/*.o bin/prog bin/testValgrind
