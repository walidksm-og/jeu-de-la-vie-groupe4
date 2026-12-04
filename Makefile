# Jeu de la vie — compilation sous Linux (Ubuntu / Linux Mint)
# Prérequis : sudo apt-get install g++ make libsfml-dev
#
#   make            compile le programme (jeu_de_la_vie) et les tests (tests_unitaires)
#   make test       compile puis lance les tests unitaires
#   make tsan       relance les tests avec ThreadSanitizer (vérifie le calcul parallèle)
#   make demo       lance le mode console sur l'exemple de l'énoncé
#   make clean      supprime les fichiers compilés (dossier build/ et exécutables)
#   make CXX=clang++   compile avec Clang au lieu de GCC
#
# Compilation séparée : chaque fichier .cpp est compilé à part en un fichier objet .o,
# rangé dans build/. Au make suivant, seuls les .cpp modifiés (ou qui incluent un .h
# modifié) sont recompilés, puis l'édition de liens réunit les .o.

CXX      ?= g++
# -g : informations de débogage (pour gdb) ; -pthread : pour utiliser std::thread
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -g -pthread -Isrc
# -MMD -MP : g++ écrit à côté de chaque .o un fichier .d qui liste les .h inclus
DEPFLAGS := -MMD -MP
LDSFML   := -lsfml-graphics -lsfml-window -lsfml-system
BUILD    := build

SRC_METIER  := $(wildcard src/metier/*.cpp)
SRC_DONNEES := $(wildcard src/donnees/*.cpp)
SRC_PRESENT := $(wildcard src/presentation/*.cpp)
SRC_TESTS   := $(wildcard tests/*.cpp)
HEADERS     := $(wildcard src/*/*.h tests/*.h)

# src/metier/Grille.cpp -> build/src/metier/Grille.o
OBJ_COMMUNS := $(patsubst %.cpp,$(BUILD)/%.o,$(SRC_METIER) $(SRC_DONNEES))
OBJ_PROG    := $(OBJ_COMMUNS) $(patsubst %.cpp,$(BUILD)/%.o,$(SRC_PRESENT) src/main.cpp)
OBJ_TESTS   := $(OBJ_COMMUNS) $(patsubst %.cpp,$(BUILD)/%.o,$(SRC_TESTS))

PROGRAMME := jeu_de_la_vie
TESTS     := tests_unitaires

.PHONY: all test tsan demo clean

all: $(PROGRAMME) $(TESTS)

# Édition de liens : refaite seulement si l'un des .o a changé.
$(PROGRAMME): $(OBJ_PROG)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDSFML)

# Les tests n'ont pas besoin de SFML : ils ne testent que les couches métier et données.
$(TESTS): $(OBJ_TESTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Un .o par .cpp : recompilé si le .cpp, ou l'un des .h listés dans son .d, a changé.
$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(sort $(OBJ_PROG:.o=.d) $(OBJ_TESTS:.o=.d))

test: $(TESTS)
	./$(TESTS)

# ThreadSanitizer : les tests sont recompilés avec -fsanitize=thread, qui signale toute
# donnée lue et modifiée en même temps par deux threads sans protection.
# setarch -R lance le programme sans adresses aléatoires (ASLR) : sinon ThreadSanitizer
# refuse de démarrer sur les noyaux Linux récents (« unexpected memory mapping »).
tsan: $(SRC_METIER) $(SRC_DONNEES) $(SRC_TESTS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -fsanitize=thread $(SRC_METIER) $(SRC_DONNEES) $(SRC_TESTS) -o tests_tsan
	setarch $$(uname -m) -R ./tests_tsan

demo: $(PROGRAMME)
	./$(PROGRAMME) exemples/enonce.txt --console --iterations 8

clean:
	rm -rf $(BUILD) $(PROGRAMME) $(TESTS) tests_tsan
