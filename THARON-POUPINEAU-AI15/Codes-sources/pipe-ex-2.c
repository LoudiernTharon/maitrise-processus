# include <stdio.h>
# include <stdlib.h>

// 1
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


// 2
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
}

// 3
void lire_pere_bis(int* nb, char* name)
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
        exit(EXIT_FAILURE);
    }
}

// 4
int main()
{
    int nb = 42;
    char* filename = "tempfile.txt";

    // Simuler le comportement du fils
    ecrire_fils(nb, filename);

    // Simuler le comportement du père
    int lu_nb;
    lire_pere_bis(&lu_nb, filename);
    printf("Nombre lu depuis le fichier: %d\n", lu_nb);

    return 0;
}