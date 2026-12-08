#include <unistd.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const char welcome[] = "Welcome to Custom Shell!\n";
    const char exit_msg[] = "Pour quitter, tapez 'exit'.\n";
    const char prompt[] = "CuSH % ";
    char input[256];
    const char exit_ack[]="Vous avez tapé exit, au revoir!\n";
    ssize_t n;

    write(STDOUT_FILENO, welcome, sizeof(welcome) - 1);
    write(STDOUT_FILENO, exit_msg, sizeof(exit_msg) - 1);
   
    
    while (1) {
        write(STDOUT_FILENO, prompt, sizeof(prompt)-1);
        n = read(STDIN_FILENO, input, sizeof(input) - 1);

        if (n <= 0)
            break;                              // EOF ou erreur

        input[n] = '\0';
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0){
            write(STDOUT_FILENO, exit_ack, sizeof(exit_ack)-1);
            break;
           }

        
    }

    return 0;
}
