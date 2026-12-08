#include <unistd.h>

int main(void)
{
    const char welcome[] = "Welcome to ENSEA Shell!\n";
    const char exit_msg[] = "Pour quitter, tapez 'exit'.\n";
    const char prompt[] = "enseash % ";

    write(STDOUT_FILENO, welcome, sizeof(welcome) - 1);
    write(STDOUT_FILENO, exit_msg, sizeof(exit_msg) - 1);
    write(STDOUT_FILENO, prompt, sizeof(prompt) - 1);

    return 0;
}