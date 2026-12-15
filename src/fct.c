
#include <unistd.h>
#include <sys/wait.h>

#include "fct.h"

/* Display a positive integer using write(). */
int display_number(int number)
{
    char digits[10];
    int length = 0;

    do {
        digits[length] = (char)('0' + number % 10);
        number /= 10;
        length++;
    } while (number > 0);

    while (length > 0) {
        length--;

        if (write(STDOUT_FILENO, &digits[length], 1) == -1) {
            return -1;
        }
    }

    return 0;
}

/* Display the prompt with the status of the previous command. */
int display_prompt(int status, int has_previous_command)
{
    static const char SHELL_PROMPT[] = "CuSH % ";
    static const char EXIT_PROMPT[] = "CuSH [exit:";
    static const char SIGNAL_PROMPT[] = "CuSH [sign:";
    static const char PROMPT_END[] = "] % ";

    if (!has_previous_command) {
        return write(STDOUT_FILENO, SHELL_PROMPT,
                     sizeof(SHELL_PROMPT) - 1) == -1 ? -1 : 0;
    }

    if (WIFEXITED(status)) {
        if (write(STDOUT_FILENO, EXIT_PROMPT,
                  sizeof(EXIT_PROMPT) - 1) == -1) {
            return -1;
        }

        if (display_number(WEXITSTATUS(status)) == -1) {
            return -1;
        }
    } else if (WIFSIGNALED(status)) {
        if (write(STDOUT_FILENO, SIGNAL_PROMPT,
                  sizeof(SIGNAL_PROMPT) - 1) == -1) {
            return -1;
        }

        if (display_number(WTERMSIG(status)) == -1) {
            return -1;
        }
    }

    if (write(STDOUT_FILENO, PROMPT_END,
              sizeof(PROMPT_END) - 1) == -1) {
        return -1;
    }

    return 0;
}
