#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void)
{
    const char welcome[] = "Welcome to Custom Shell!\n";
    const char exit_msg[] = "Pour quitter, tapez 'exit'.\n";
    const char prompt[]  = "CuSH % ";
    const char exit_ack[] = "Au revoir!\n";
    char input[256];
    ssize_t n;

    write(STDOUT_FILENO, welcome, sizeof(welcome) - 1);
    write(STDOUT_FILENO, exit_msg, sizeof(exit_msg) - 1);

    while (1) {
        write(STDOUT_FILENO, prompt, sizeof(prompt) - 1);
        n = read(STDIN_FILENO, input, sizeof(input) - 1);

        if (n <0)
            break;
        if (n == 0) {                        // Ctrl+D : même comportement que exit
            write(STDOUT_FILENO, "\n", 1); // saut de ligne pour garder le terminal propre
            write(STDOUT_FILENO, exit_ack, sizeof(exit_ack) - 1);
            return 0;
        }

        input[n] = '\0';
        input[strcspn(input, "\n")] = '\0';

        if (input[0] == '\0')                   // ligne vide
            continue;


        if (strcmp(input, "exit") == 0 ){       // builtin, géré par le père
            write(STDOUT_FILENO, exit_ack, sizeof(exit_ack) - 1);
            return 0;
        }

        // Découpage en arguments
        char *argv[64];
        int argc = 0;
        char *tok = strtok(input, " \t");
        while (tok != NULL && argc < 63) {
            argv[argc++] = tok;
            tok = strtok(NULL, " \t");
        }
        argv[argc] = NULL;

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
        } else if (pid == 0) {                  // processus fils
            execvp(argv[0], argv);
            perror("execvp");                   // atteint seulement si exec échoue
            _exit(127);
        } else {                                // processus père
            int status;
            wait(&status);                      // attend la fin du fils
        }
    }

    return 0;
}