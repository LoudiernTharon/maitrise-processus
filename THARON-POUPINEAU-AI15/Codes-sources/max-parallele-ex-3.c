#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define SEUIL 1000  // Seuil pour la recherche séquentielle
#define TAILLE 10000 // Taille du tableau

// Fonctions de l'exercice 2 réutilisées
void ecrire_fils(int nb, char* name)
{
    FILE* f = fopen(name, "w");
    if (f == NULL)
    {
        perror("Erreur lors de l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }
    fprintf(f, "%d\n", nb);
    fclose(f);
}

void lire_pere(int* nb, char* name)
{
    FILE* f = fopen(name, "r");
    if (f == NULL)
    {
        perror("Erreur lors de l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }
    fscanf(f, "%d", nb);
    fclose(f);
    if (remove(name) != 0)
    {
        perror("Erreur lors de la suppression du fichier");
    }
}

// 1. Fonction qui retourne le maximum de deux entiers
int maxi(int i, int j)
{
    return (i > j) ? i : j;
}

// 2. Fonction qui retourne le maximum d'un sous-tableau
int max_seq(int* tab, int debut, int fin)
{
    int maximum = tab[debut];
    for (int i = debut + 1; i <= fin; i++)
    {
        if (tab[i] > maximum)
        {
            maximum = tab[i];
        }
    }
    return maximum;
}

// 3. Fonction récursive de recherche du maximum en parallèle
int max_parallele(int* tab, int debut, int fin, int niveau)
{
    int taille = fin - debut + 1;
    
    // Si le tableau est petit, recherche séquentielle
    if (taille <= SEUIL)
    {
        printf("Processus %d: recherche séquentielle de %d à %d\n", getpid(), debut, fin);
        return max_seq(tab, debut, fin);
    }
    
    // Sinon, diviser en deux parties
    int milieu = debut + (fin - debut) / 2;
    
    // Création de noms de fichiers uniques
    char name1[50], name2[50];
    sprintf(name1, "temp_max_%d_1.txt", getpid());
    sprintf(name2, "temp_max_%d_2.txt", getpid());
    
    pid_t pid1 = fork();
    
    if (pid1 < 0)
    {
        perror("Erreur fork");
        exit(EXIT_FAILURE);
    }
    else if (pid1 == 0)
    {
        // Premier fils: première moitié
        printf("Fils1 %d: cherche max de %d à %d\n", getpid(), debut, milieu);
        int max1 = max_parallele(tab, debut, milieu, niveau + 1);
        ecrire_fils(max1, name1);
        exit(0);
    }
    
    pid_t pid2 = fork();
    
    if (pid2 < 0)
    {
        perror("Erreur fork");
        exit(EXIT_FAILURE);
    }
    else if (pid2 == 0)
    {
        // Deuxième fils: deuxième moitié
        printf("Fils2 %d: cherche max de %d à %d\n", getpid(), milieu + 1, fin);
        int max2 = max_parallele(tab, milieu + 1, fin, niveau + 1);
        ecrire_fils(max2, name2);
        exit(0);
    }
    
    // Père attend ses fils
    wait(NULL);
    wait(NULL);
    
    // Lit les résultats
    int max1, max2;
    lire_pere(&max1, name1);
    lire_pere(&max2, name2);
    
    int resultat = maxi(max1, max2);
    printf("Processus %d: max(%d, %d) = %d\n", getpid(), max1, max2, resultat);
    
    return resultat;
}

int main()
{
    int* tableau;
    int maximum;
    
    // Allocation et initialisation du tableau
    tableau = (int*)malloc(TAILLE * sizeof(int));
    if (tableau == NULL)
    {
        perror("Erreur allocation mémoire");
        exit(EXIT_FAILURE);
    }
    
    // Initialisation avec des valeurs aléatoires
    srand(time(NULL));
    printf("Initialisation du tableau de %d éléments...\n", TAILLE);
    for (int i = 0; i < TAILLE; i++)
    {
        tableau[i] = rand() % 10000;
    }
    
    // Placer une valeur maximale connue pour vérification
    int max_connu = 99999;
    int pos_max = rand() % TAILLE;
    tableau[pos_max] = max_connu;
    printf("Maximum connu placé: %d à la position %d\n\n", max_connu, pos_max);
    
    // Recherche parallèle du maximum
    printf("=== Début de la recherche parallèle ===\n");
    maximum = max_parallele(tableau, 0, TAILLE - 1, 0);
    
    printf("\n=== Résultat final ===\n");
    printf("Maximum trouvé: %d\n", maximum);
    
    // Vérification
    int max_verif = max_seq(tableau, 0, TAILLE - 1);
    printf("Vérification séquentielle: %d\n", max_verif);
    
    if (maximum == max_verif)
    {
        printf("✓ Résultat correct!\n");
    }
    else
    {
        printf("✗ Erreur dans le calcul!\n");
    }
    
    free(tableau);
    return 0;
}
