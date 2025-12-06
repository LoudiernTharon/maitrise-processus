# Devoir SR01/AI15 - Maîtrise des Processus
**THARON - POUPINEAU**  
Décembre 2025

## Structure du projet

```
THARON-POUPINEAU-AI15/
├── Codes-sources/
│   ├── zombie.c              # Exercice 1.5 - Processus zombie
│   ├── pipe-ex-2.c           # Exercice 2.1-4 - Communication par fichiers
│   ├── signaux-ex-2.c        # Exercice 2.5 - Synchronisation par signaux
│   └── max-parallele-ex-3.c  # Exercice 3 - Recherche parallèle du maximum
├── Rapport/
│   └── rapport.tex           # Rapport LaTeX complet
└── bin/                      # Exécutables (créé à la compilation)
```

## Compilation

### Compiler tous les programmes
```bash
make all
```

### Compiler un programme spécifique
```bash
make zombie
make pipe-ex-2
make signaux-ex-2
make max-parallele
```

## Exécution

### Exercice 1 - Processus zombie
```bash
./THARON-POUPINEAU-AI15/bin/zombie
```
Observation : Le processus fils termine rapidement tandis que le père dort 60 secondes. 
Pendant ce temps, le fils est dans l'état zombie (vérifiable avec `ps aux | grep zombie`).

### Exercice 2 - Communication par fichiers
```bash
./THARON-POUPINEAU-AI15/bin/pipe-ex-2
```
Démonstration simple de communication père-fils via fichier.

### Exercice 2.5 - Synchronisation par signaux
```bash
./THARON-POUPINEAU-AI15/bin/signaux-ex-2
```
Synchronisation de 2 fils et du père avec SIGUSR1 et SIGUSR2.

### Exercice 3 - Recherche parallèle du maximum
```bash
./THARON-POUPINEAU-AI15/bin/max-parallele-ex-3
```
Recherche du maximum dans un tableau de 10000 éléments en utilisant 
plusieurs processus avec division récursive.

## Génération du rapport PDF

### Prérequis
- Installation de LaTeX (texlive-full recommandé)
- Packages : tikz, listings, geometry, babel

### Compilation
```bash
make rapport
```

Le fichier PDF sera généré dans `THARON-POUPINEAU-AI15/Rapport/rapport.pdf`

## Nettoyage

### Supprimer les exécutables
```bash
make clean
```

### Nettoyage complet (inclut les fichiers LaTeX temporaires)
```bash
make distclean
```

## Réponses aux questions

### Exercice 1.1 - Nombre de processus créés
**Réponse : 3 processus** sont créés par `fork() && ( fork() || fork() );`

### Exercice 1.2 - Arbre généalogique
```
P0 (initial)
├── P1 (1er fork, n'exécute rien après)
└── P2 (2ème fork, dans la partie droite du &&)
    └── P3 (3ème fork, dans la partie droite du ||)
```

## Notes techniques

- **Seuil de recherche séquentielle** : 1000 éléments
- **Taille du tableau test** : 10000 éléments
- **Signaux utilisés** : SIGUSR1, SIGUSR2
- **Standard POSIX** : _POSIX_C_SOURCE=200809L

## Auteurs
- THARON Loudiern
- POUPINEAU

UTC - AI15/SR01 - Décembre 2025
