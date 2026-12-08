
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

/* Maximum number of characters read from the terminal. */
#define INPUT_SIZE 256

/* Maximum number of command arguments. */
#define ARGV_SIZE 64

/* Messages displayed by the shell. */
static const char WELCOME_MESSAGE[] = "Welcome to Custom Shell!\n";
static const char EXIT_MESSAGE[] = "Pour quitter, tapez 'exit'.\n";
static const char EXIT_ACK[] = "Au revoir!\n";
static const char SHELL_PROMPT[] = "CuSH % ";
static const char EXIT_PROMPT[] = "CuSH [exit:";
static const char SIGNAL_PROMPT[] = "CuSH [sign:";
static const char PROMPT_END[] = "] % ";
static const char NEW_LINE[] = "\n";
static const char FORK_ERROR[] = "CuSH: fork failed.\n";
static const char EXEC_ERROR[] = "CuSH: command execution failed.\n";
static const char WAIT_ERROR[] = "CuSH: wait failed.\n";

/* Display a positive integer using write(). */
static int display_number(int number)
{
    char digits[INPUT_SIZE];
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
static int display_prompt(int status, int has_previous_command)
{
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

int main(void)
{
    char input[INPUT_SIZE];
    ssize_t n;
    int status = 0;
    int has_previous_command = 0;

    /* Display the welcome message. */
    if (write(STDOUT_FILENO, WELCOME_MESSAGE,
              sizeof(WELCOME_MESSAGE) - 1) == -1) {
        return EXIT_FAILURE;
    }

    if (write(STDOUT_FILENO, EXIT_MESSAGE,
              sizeof(EXIT_MESSAGE) - 1) == -1) {
        return EXIT_FAILURE;
    }

    while (1) {
        /* Display the prompt. */
        if (display_prompt(status, has_previous_command) == -1) {
            return EXIT_FAILURE;
        }

        /* Read a command from the terminal. */
        n = read(STDIN_FILENO, input, sizeof(input) - 1);

        if (n == -1) {
            return EXIT_FAILURE;
        }

        if (n == 0) {
            write(STDOUT_FILENO, NEW_LINE, sizeof(NEW_LINE) - 1);
            write(STDOUT_FILENO, EXIT_ACK, sizeof(EXIT_ACK) - 1);
            return EXIT_SUCCESS;
        }

        input[n] = '\0';
        input[strcspn(input, "\n")] = '\0';

        /* Ignore empty commands. */
        if (input[0] == '\0') {
            continue;
        }

        /* Handle the exit command in the parent process. */
        if (strcmp(input, "exit") == 0) {
            write(STDOUT_FILENO, EXIT_ACK, sizeof(EXIT_ACK) - 1);
            return EXIT_SUCCESS;
        }

        /* Split the command into arguments. */
        char *argv[ARGV_SIZE];
        int argc = 0;
        char *token = strtok(input, " \t");

        while (token != NULL && argc < ARGV_SIZE - 1) {
            argv[argc] = token;
            argc++;
            token = strtok(NULL, " \t");
        }

        argv[argc] = NULL;

        /* Create a child process. */
        pid_t pid = fork();

        if (pid == -1) {
            write(STDERR_FILENO, FORK_ERROR,
                  sizeof(FORK_ERROR) - 1);
        } else if (pid == 0) {
            /* Execute the command in the child process. */
            execvp(argv[0], argv);

            write(STDERR_FILENO, EXEC_ERROR,
                  sizeof(EXEC_ERROR) - 1);
            _exit(127);
        } else {
            /* Wait for the child and retrieve its status. */
            if (waitpid(pid, &status, 0) == -1) {
                write(STDERR_FILENO, WAIT_ERROR,
                      sizeof(WAIT_ERROR) - 1);
            } else {
                has_previous_command = 1;
            }
        }
    }
}
