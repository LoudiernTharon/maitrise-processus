# Makefile pour compiler les programmes du devoir SR01/AI15
# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -D_POSIX_C_SOURCE=200809L
LDFLAGS = 

# Répertoires
SRC_DIR = THARON-POUPINEAU-AI15/Codes-sources
BIN_DIR = THARON-POUPINEAU-AI15/bin

# Fichiers sources
SOURCES = $(wildcard $(SRC_DIR)/*.c)
EXECUTABLES = $(patsubst $(SRC_DIR)/%.c, $(BIN_DIR)/%, $(SOURCES))

# Règle par défaut
all: $(BIN_DIR) $(EXECUTABLES)

# Création du répertoire bin
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Règle générique pour compiler les fichiers .c
$(BIN_DIR)/%: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

# Règles individuelles (pour faciliter la compilation)
zombie: $(BIN_DIR)/zombie

pipe-ex-2: $(BIN_DIR)/pipe-ex-2

signaux-ex-2: $(BIN_DIR)/signaux-ex-2

max-parallele: $(BIN_DIR)/max-parallele-ex-3

# Nettoyage
clean:
	rm -rf $(BIN_DIR)
	rm -f $(SRC_DIR)/*.out
	rm -f *.txt
	rm -f temp_*.txt
	rm -f fichier_*.txt

# Nettoyage complet (inclut les fichiers de rapport)
distclean: clean
	cd THARON-POUPINEAU-AI15/Rapport && rm -f *.aux *.log *.toc *.out *.pdf

# Test de tous les programmes
test: all
	@echo "=== Test zombie ==="
	@$(BIN_DIR)/zombie &
	@sleep 2
	@echo "\n=== Test pipe-ex-2 ==="
	@$(BIN_DIR)/pipe-ex-2
	@echo "\n=== Test signaux-ex-2 ==="
	@$(BIN_DIR)/signaux-ex-2
	@echo "\n=== Test max-parallele ==="
	@$(BIN_DIR)/max-parallele-ex-3

# Compilation du rapport PDF
rapport:
	cd THARON-POUPINEAU-AI15/Rapport && pdflatex rapport.tex && pdflatex rapport.tex

# Afficher l'aide
help:
	@echo "Makefile pour le devoir SR01/AI15"
	@echo ""
	@echo "Cibles disponibles:"
	@echo "  all            - Compile tous les programmes"
	@echo "  zombie         - Compile zombie.c"
	@echo "  pipe-ex-2      - Compile pipe-ex-2.c"
	@echo "  signaux-ex-2   - Compile signaux-ex-2.c"
	@echo "  max-parallele  - Compile max-parallele-ex-3.c"
	@echo "  clean          - Supprime les exécutables et fichiers temporaires"
	@echo "  distclean      - Nettoyage complet"
	@echo "  test           - Compile et teste tous les programmes"
	@echo "  rapport        - Compile le rapport LaTeX en PDF"
	@echo "  help           - Affiche cette aide"

.PHONY: all clean distclean test rapport help zombie pipe-ex-2 signaux-ex-2 max-parallele
