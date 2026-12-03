# Jeu de la vie — compilation sous Linux (Ubuntu / Linux Mint)
# Prérequis : sudo apt-get install g++ make libsfml-dev
#
#   make            compile les tests unitaires (tests_unitaires)
#   make test       compile puis lance les tests unitaires
#   make clean      supprime les fichiers compilés
#   make CXX=clang++   compile avec Clang au lieu de GCC

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Isrc

SRC_METIER  := $(wildcard src/metier/*.cpp)
SRC_DONNEES := $(wildcard src/donnees/*.cpp)
SRC_TESTS   := $(wildcard tests/*.cpp)
HEADERS     := $(wildcard src/*/*.h tests/*.h)

TESTS     := tests_unitaires

.PHONY: all test clean

all: $(TESTS)

# Les tests n'ont pas besoin de SFML : ils ne testent que les couches métier et données.
$(TESTS): $(SRC_METIER) $(SRC_DONNEES) $(SRC_TESTS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC_METIER) $(SRC_DONNEES) $(SRC_TESTS) -o $@

test: $(TESTS)
	./$(TESTS)

clean:
	rm -f $(TESTS)
