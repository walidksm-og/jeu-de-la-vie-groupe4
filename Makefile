# Jeu de la vie — compilation sous Linux (Ubuntu / Linux Mint)
# Prérequis : sudo apt-get install g++ make libsfml-dev
#
#   make               vérifie que tout le code compile sans aucun avertissement
#   make CXX=clang++   même vérification avec Clang au lieu de GCC
#
# Le programme et les tests seront ajoutés dès que leurs fichiers existeront.

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Isrc
SOURCES  := $(wildcard src/*/*.cpp)

.PHONY: all

# Compile chaque fichier source sans créer d'exécutable (il n'y a pas encore de fonction main).
all:
	@for f in $(SOURCES); do echo "$(CXX) -c $$f"; $(CXX) $(CXXFLAGS) -c $$f -o /dev/null || exit 1; done
