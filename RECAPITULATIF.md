# RÉCAPITULATIF DEVOIR SR01/AI15 - THARON-POUPINEAU
## ✅ DEVOIR COMPLET ET PRÊT À SOUMETTRE

---

## 📁 Fichiers générés

### Codes sources (100% complétés)
1. ✅ **zombie.c** - Exercice 1.5 : Création d'un processus zombie
2. ✅ **pipe-ex-2.c** - Exercice 2.1-4 : Communication par fichiers
3. ✅ **signaux-ex-2.c** - Exercice 2.5 : Synchronisation par signaux
4. ✅ **max-parallele-ex-3.c** - Exercice 3 : Recherche parallèle du maximum

### Documentation
5. ✅ **rapport.pdf** - Rapport LaTeX complet (5 pages)
6. ✅ **README.md** - Documentation d'utilisation

### Fichiers de build
7. ✅ **Makefile** - Compilation automatique de tous les programmes
8. ✅ **create_submission.sh** - Script de création de l'archive

---

## 📋 Réponses aux exercices

### Exercice 1

**Q1: Nombre de processus créés par `fork() && ( fork() || fork() );`**
- Réponse: **3 processus** (P1, P2, P3)
- Explication détaillée dans le rapport avec arbre généalogique

**Q2: Arbre généalogique**
```
P0 (initial)
├── P1 (créé par 1er fork, n'exécute rien après)
└── P2 (créé par 2ème fork)
    └── P3 (créé par 3ème fork)
```

**Q3: Processus zombie**
- Code implémenté dans `zombie.c`
- Père dort 60s, fils termine immédiatement
- État zombie observable avec `ps aux | grep zombie`

### Exercice 2

**Q1-4: Communication par fichiers**
- `ecrire_fils()`: Écrit un entier dans un fichier
- `lire_pere()`: Lit et supprime le fichier
- Implémenté dans `pipe-ex-2.c`

**Q5: Synchronisation par signaux**
- Fils2 → écrit nb2 → signale Fils1
- Fils1 → écrit nb1 → signale Père
- Père → lit nb1 et nb2
- Signaux: SIGUSR1, SIGUSR2
- Code dans `signaux-ex-2.c`

### Exercice 3

**Recherche parallèle du maximum**
- Division récursive du tableau
- Seuil: 1000 éléments → recherche séquentielle
- Au-dessus: création de 2 fils (moitié gauche/droite)
- Communication par fichiers temporaires
- Vérification automatique du résultat

Fonctions:
1. `maxi(i, j)` - Maximum de 2 entiers
2. `max_seq(tab, debut, fin)` - Recherche séquentielle
3. `max_parallele(tab, debut, fin, niveau)` - Recherche parallèle récursive

---

## 🔧 Utilisation

### Compilation
```bash
make all              # Compile tous les programmes
make zombie           # Compile zombie.c
make pipe-ex-2        # Compile pipe-ex-2.c
make signaux-ex-2     # Compile signaux-ex-2.c
make max-parallele    # Compile max-parallele-ex-3.c
make rapport          # Génère rapport.pdf
```

### Exécution
```bash
./THARON-POUPINEAU-AI15/bin/zombie
./THARON-POUPINEAU-AI15/bin/pipe-ex-2
./THARON-POUPINEAU-AI15/bin/signaux-ex-2
./THARON-POUPINEAU-AI15/bin/max-parallele-ex-3
```

### Création de l'archive finale
```bash
./create_submission.sh
```
**Résultat:** `THARON-POUPINEAU-AI15-devoir2.zip` (100 KB)

---

## 📦 Contenu de l'archive à soumettre

```
THARON-POUPINEAU-AI15-devoir2.zip (100 KB)
├── THARON-POUPINEAU-AI15/
│   ├── Codes-sources/
│   │   ├── zombie.c
│   │   ├── pipe-ex-2.c
│   │   ├── signaux-ex-2.c
│   │   └── max-parallele-ex-3.c
│   ├── Rapport/
│   │   └── rapport.pdf (5 pages, 94 KB)
│   └── README.md
```

---

## ✅ Checklist de vérification

- [x] Tous les codes sources compilent sans warning
- [x] Tous les programmes ont été testés et fonctionnent
- [x] Le rapport PDF est généré (5 pages)
- [x] Tous les exercices sont traités
- [x] L'archive ZIP est créée
- [x] Taille raisonnable (100 KB)
- [x] README.md inclus avec instructions
- [x] Code respecte SIMPLICITÉ et EFFICACITÉ

---

## 📝 Points clés du rapport

1. **Introduction** - Présentation des concepts
2. **Exercice 1** - Analyse détaillée de fork(), arbre généalogique, zombies
3. **Exercice 2** - Communication inter-processus et signaux
4. **Exercice 3** - Parallélisme et recherche du maximum
5. **Compilation et exécution** - Instructions détaillées
6. **Conclusion** - Synthèse des apprentissages

---

## 🎯 Prochaines étapes

1. ✅ Vérifier que `THARON-POUPINEAU-AI15-devoir2.zip` existe
2. ✅ Tester l'archive en l'extrayant dans un autre répertoire
3. ✅ Soumettre sur Moodle avant le **28 décembre 2025**

---

## 💡 Principes respectés

✅ **SIMPLICITÉ**
- Code clair et commenté
- Réutilisation des fonctions
- Structure logique

✅ **EFFICACITÉ**
- Recherche parallèle du maximum
- Synchronisation efficace par signaux
- Communication optimisée

---

**État: PRÊT POUR SOUMISSION ✅**
