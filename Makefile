# Jeu de la vie — compilation sous Linux (Ubuntu / Linux Mint)
# Prérequis : sudo apt-get install g++ make libsfml-dev
#
#   make            compile le programme (jeu_de_la_vie) et les tests (tests_unitaires)
#   make test       compile puis lance les tests unitaires
#   make demo       lance le mode console sur l'exemple de l'énoncé
#   make clean      supprime les fichiers compilés
#   make CXX=clang++   compile avec Clang au lieu de GCC

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Isrc
LDSFML   := -lsfml-graphics -lsfml-window -lsfml-system

SRC_METIER  := $(wildcard src/metier/*.cpp)
SRC_DONNEES := $(wildcard src/donnees/*.cpp)
SRC_PRESENT := $(wildcard src/presentation/*.cpp)
SRC_TESTS   := $(wildcard tests/*.cpp)
HEADERS     := $(wildcard src/*/*.h tests/*.h)

PROGRAMME := jeu_de_la_vie
TESTS     := tests_unitaires

.PHONY: all test demo clean

all: $(PROGRAMME) $(TESTS)

$(PROGRAMME): $(SRC_METIER) $(SRC_DONNEES) $(SRC_PRESENT) src/main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC_METIER) $(SRC_DONNEES) $(SRC_PRESENT) src/main.cpp -o $@ $(LDSFML)

# Les tests n'ont pas besoin de SFML : ils ne testent que les couches métier et données.
$(TESTS): $(SRC_METIER) $(SRC_DONNEES) $(SRC_TESTS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC_METIER) $(SRC_DONNEES) $(SRC_TESTS) -o $@

test: $(TESTS)
	./$(TESTS)

demo: $(PROGRAMME)
	./$(PROGRAMME) exemples/enonce.txt --console --iterations 8

clean:
	rm -f $(PROGRAMME) $(TESTS)
