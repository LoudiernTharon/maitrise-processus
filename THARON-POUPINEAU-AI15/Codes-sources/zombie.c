# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/types.h>
# include <sys/wait.h>

int main (void) 
{
    pid_t pid;
    pid = fork(); // création d'un processus enfant

    if (pid < 0) 
    { // échec du fork
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) 
    { // processus enfant
        printf("Processus enfant (PID: %d) en sommeil pendant 60 secondes...\n", getpid());
        sleep(60); // le processus enfant se met en sommeil pendant 60 secondes
        printf("Processus enfant (PID: %d) se réveille et termine.\n", getpid());
        exit(0); // le processus enfant termine
    }
    else 
    { // processus parent
        printf("Processus parent (PID: %d) attend la fin du processus enfant (PID: %d)...\n", getpid(), pid);
        wait(NULL); // le processus parent attend la fin du processus enfant
        printf("Processus parent (PID: %d) a détecté la fin du processus enfant (PID: %d).\n", getpid(), pid);
    }

    return 0;
}