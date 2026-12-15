#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>
#include <time.h>

#include "fct.h"

/* Messages displayed by the shell. */
const char WELCOME_MESSAGE[] = "Welcome to Custom Shell!\n";
const char EXIT_MESSAGE[] = "Pour quitter, tapez 'exit'.\n";
const char EXIT_ACK[] = "Au revoir!\n";
const char SHELL_PROMPT[] = "CuSH % ";
const char EXIT_PROMPT[] = "CuSH [exit:";
const char SIGNAL_PROMPT[] = "CuSH [sign:";
const char PROMPT_END[] = "ms] % ";
const char PROMPT_SEPARATOR[] = "|";
const char NEW_LINE[] = "\n";
const char FORK_ERROR[] = "CuSH: fork failed.\n";
const char EXEC_ERROR[] = "CuSH: command execution failed.\n";
const char WAIT_ERROR[] = "CuSH: wait failed.\n";
const char SYNTAX_ERROR[] = "CuSH: syntax error, missing file name.\n";
const char OPEN_ERROR[] = "CuSH: cannot open file.\n";
const char LINE_TOO_LONG[] = "CuSH: line too long.\n";
const char TOO_MANY_ARGS[] = "CuSH: too many arguments.\n";

/* Display a string using write(). */
int print_str(const char *s)
{
    return write(STDOUT_FILENO, s, strlen(s)) == -1 ? -1 : 0;
}

/* Display an error string on stderr using write(). */
int print_err(const char *s)
{
    return write(STDERR_FILENO, s, strlen(s)) == -1 ? -1 : 0;
}

/* Display a positive integer using write(). */
int display_number(long number)
{
    char digits[21];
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


/* Display the welcome message. */
int display_welcome_msg(void)
{
    if (print_str(WELCOME_MESSAGE) == -1) {
        return -1;
    }

    if (print_str(EXIT_MESSAGE) == -1) {
        return -1;
    }

    return 0;
}


/* Display the prompt with the status of the previous command. ex: CuSH % / CuSH [exit:0|9ms] % / CuSH [sign:9|45ms] % */
int display_prompt(int status, int has_previous_command,
                   long elapsed_ms)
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

    if (write(STDOUT_FILENO, PROMPT_SEPARATOR,
              sizeof(PROMPT_SEPARATOR) - 1) == -1) {
        return -1;
    }

    if (display_number(elapsed_ms) == -1) {
        return -1;
    }

    if (write(STDOUT_FILENO, PROMPT_END,
              sizeof(PROMPT_END) - 1) == -1) {
        return -1;
    }

    return 0;
}

/* Read one line from the terminal, without the trailing newline.
 * Return the line length, READ_EOF on Ctrl+D (empty or non empty line),
 * READ_TOO_LONG if the line does not fit in the buffer (the rest of the
 * line is discarded), or READ_ERROR on error. */
int read_line(char *buf, size_t size)
{
    size_t len = 0;
    int too_long = 0;
    char c;
    ssize_t n;

    while (1) {
        n = read(STDIN_FILENO, &c, 1);

        if (n == -1) {
            if (errno == EINTR) {
                continue;
            }

            return READ_ERROR;
        }

        if (n == 0) {
            /* Detection of Ctrl+D (on an empty or a non empty line) */
            return READ_EOF;
        }

        if (c == '\n') {
            break;
        }

        if (len < size - 1) {
            buf[len] = c;
            len++;
        } else {
            too_long = 1;
        }
    }

    buf[len] = '\0';   /* chaîne valide dans tous les cas */

    return too_long ? READ_TOO_LONG : (int)len;
}

/* Return the current monotonic time in nanoseconds, or -1 on error. */
long long now_ns(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
        return -1;
    }

    return (long long)ts.tv_sec * 1000000000LL + ts.tv_nsec;
}