#!/bin/bash
# Script pour créer l'archive du devoir à remettre

echo "=== Création de l'archive du devoir SR01/AI15 ==="

# Nettoyage avant archivage
echo "1. Nettoyage des fichiers temporaires..."
make -f Makefile clean 2>/dev/null
cd THARON-POUPINEAU-AI15/Rapport
rm -f *.aux *.log *.toc *.out 2>/dev/null
cd ../..

# Compilation des programmes
echo "2. Compilation des programmes..."
make -f Makefile all

# Compilation du rapport
echo "3. Compilation du rapport PDF..."
cd THARON-POUPINEAU-AI15/Rapport
pdflatex -interaction=nonstopmode rapport.tex > /dev/null 2>&1
pdflatex -interaction=nonstopmode rapport.tex > /dev/null 2>&1
rm -f *.aux *.log *.toc *.out 2>/dev/null
cd ../..

# Vérification
if [ ! -f "THARON-POUPINEAU-AI15/Rapport/rapport.pdf" ]; then
    echo "ERREUR: Le rapport PDF n'a pas été généré!"
    exit 1
fi

# Création de l'archive
echo "4. Création de l'archive ZIP..."
ARCHIVE_NAME="THARON-POUPINEAU-AI15-devoir2.zip"

# Liste des fichiers à inclure
zip -r "$ARCHIVE_NAME" \
    THARON-POUPINEAU-AI15/Codes-sources/*.c \
    THARON-POUPINEAU-AI15/Rapport/rapport.pdf \
    THARON-POUPINEAU-AI15/README.md \
    -x "*.out" "*.o" "*.aux" "*.log" "*.toc" "*.txt"

# Affichage du contenu
echo ""
echo "=== Contenu de l'archive ==="
unzip -l "$ARCHIVE_NAME"

echo ""
echo "=== Archive créée avec succès ==="
echo "Fichier: $ARCHIVE_NAME"
echo "Taille: $(du -h "$ARCHIVE_NAME" | cut -f1)"
echo ""
echo "✓ Prêt à être soumis sur Moodle avant le 28 décembre 2025"
