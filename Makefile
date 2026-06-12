all:
	if [ ! -d "DataSet" ]; then \
	    mkdir DataSet; \
	    echo "Creation du dossier DataSet\nVoir README"; \
		exit 1; \
	fi
	if [ ! -d "DataSet/training_set" ]; then \
	    echo "Echec le dossier training_set n'existe pas\nVoir README"; \
		exit 1; \
	fi
	if [ ! -f "DataSet/movie_titles.txt" ]; then \
	    echo "Echec le fichier n'existe pas\nVoir README"; \
		exit 1; \
	fi
	if [ $$(find DataSet/training_set -type f | wc -l) -eq 17770 ]; then \
	    echo ""; \
	else \
	    echo "Il n'y a pas le bon nombre de film dans le dossier DataSet/tr 17770"; \
		exit 1; \
	fi
	
	doxygen Documentation
	echo "La Documentation est dans le fichier Docs"
	cd src/tests && make clean && make test
	cd src && make clean && make prog
	echo "\n\n\n\n\n\nLe lien de la documentation est $(shell pwd)/Docs/html/index.html \nA copier dans un navigateur\n\n\n\n"
doc:
	doxygen Documentation
prog:
	cd src && make prog
test:
	cd src/tests && make clean && make test