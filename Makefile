all:
	if [ ! -d "data/dataset" ]; then \
	    mkdir -p data/dataset; \
	    echo "Creation du dossier data/dataset\nVoir README"; \
		exit 1; \
	fi
	if [ ! -d "data/dataset/training_set" ]; then \
	    echo "Echec le dossier training_set n'existe pas\nVoir README"; \
		exit 1; \
	fi
	if [ ! -f "data/dataset/movie_titles.txt" ]; then \
	    echo "Echec le fichier n'existe pas\nVoir README"; \
		exit 1; \
	fi
	if [ $$(find data/dataset/training_set -type f | wc -l) -eq 17770 ]; then \
	    echo ""; \
	else \
	    echo "Il n'y a pas le bon nombre de film dans le dossier data/dataset/training_set 17770"; \
		exit 1; \
	fi
	
	doxygen config/Doxyfile
	echo "La Documentation est dans le dossier docs/api"
	cd src/tests && make clean && make test
	cd src && make clean && make prog
	echo "\n\n\n\n\n\nLe lien de la documentation est $(shell pwd)/docs/api/html/index.html \nA copier dans un navigateur\n\n\n\n"
doc:
	doxygen config/Doxyfile
prog:
	cd src && make prog
test:
	cd src/tests && make clean && make test
