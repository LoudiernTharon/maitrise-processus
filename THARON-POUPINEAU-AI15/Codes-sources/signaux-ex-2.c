#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

// Supprime les warnings
#define _POSIX_C_SOURCE 200809L

// Fonctions réutilisées de l'exercice 2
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

// Variables globales pour la synchronisation
volatile sig_atomic_t fils1_pret = 0;
volatile sig_atomic_t fils2_pret = 0;

// Gestionnaires de signaux
void handler_fils1(int sig)
{
    (void)sig; // Évite le warning
    fils1_pret = 1;
}

void handler_fils2(int sig)
{
    (void)sig; // Évite le warning
    fils2_pret = 1;
}

int main()
{
    pid_t pid1, pid2;
    int nb1, nb2;
    char* name1 = "fichier_fils1.txt";
    char* name2 = "fichier_fils2.txt";
    
    // Installation des gestionnaires de signaux
    signal(SIGUSR1, handler_fils1);
    signal(SIGUSR2, handler_fils2);
    
    // Création du premier fils
    pid1 = fork();
    
    if (pid1 < 0)
    {
        perror("Erreur fork fils1");
        exit(EXIT_FAILURE);
    }
    else if (pid1 == 0)
    {
        // Premier fils
        printf("Fils1 (PID: %d) attend le signal...\n", getpid());
        pause(); // Attend le signal du fils2
        
        int valeur1 = 100;
        printf("Fils1 (PID: %d) écrit %d dans %s\n", getpid(), valeur1, name1);
        ecrire_fils(valeur1, name1);
        
        // Envoie signal au père
        kill(getppid(), SIGUSR1);
        exit(0);
    }
    
    // Création du deuxième fils
    pid2 = fork();
    
    if (pid2 < 0)
    {
        perror("Erreur fork fils2");
        exit(EXIT_FAILURE);
    }
    else if (pid2 == 0)
    {
        // Deuxième fils
        sleep(1); // Petite pause pour s'assurer que fils1 est prêt
        
        int valeur2 = 200;
        printf("Fils2 (PID: %d) écrit %d dans %s\n", getpid(), valeur2, name2);
        ecrire_fils(valeur2, name2);
        
        // Envoie signal au fils1 pour qu'il écrive
        kill(pid1, SIGUSR1);
        
        // Envoie signal au père
        kill(getppid(), SIGUSR2);
        exit(0);
    }
    
    // Processus père
    printf("Père (PID: %d) attend les signaux de ses fils...\n", getpid());
    
    // Attend les signaux des deux fils
    while (!fils1_pret || !fils2_pret)
    {
        pause();
    }
    
    // Lecture des fichiers
    printf("Père (PID: %d) lit les fichiers...\n", getpid());
    lire_pere(&nb1, name1);
    lire_pere(&nb2, name2);
    
    printf("Père a lu: nb1=%d, nb2=%d\n", nb1, nb2);
    
    // Attend la fin des processus fils
    wait(NULL);
    wait(NULL);
    
    printf("Programme terminé avec succès.\n");
    
    return 0;
}
