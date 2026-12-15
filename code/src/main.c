#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "fct.h"

int main(void)
{
    char input[INPUT_SIZE];
    int n;
    int status = 0;
    long elapsed_ms = 0;
    int has_previous_command = 0;
    long long start_ns;
    long long stop_ns;

    /* The shell itself must not be killed by Ctrl+C. */
    signal(SIGINT, SIG_IGN);

    if (display_welcome_msg() == -1) return EXIT_FAILURE;

    while (1) {
        /* Display the prompt. ex: CuSH % / CuSH [exit:0|9ms] % / CuSH [sign:9|45ms] %*/
        if (display_prompt(status, has_previous_command,
                           elapsed_ms) == -1) {
            return EXIT_FAILURE;
        }

        /* Read a command from the terminal. */
        n = read_line(input, sizeof(input));

        if (n == READ_ERROR) return EXIT_FAILURE; /* erreur */

        else if (n == READ_EOF) {
            /* Detection of Ctrl+D */
            print_str(NEW_LINE);
            print_str(EXIT_ACK);
            return EXIT_SUCCESS;
        } else if (n == READ_TOO_LONG) {
            print_err(LINE_TOO_LONG);
            continue;
        }

        /* Ignore empty commands. */
        if (input[0] == '\0') {
            continue;
        }

        /* Split the command into arguments and redirection targets. */
        char *argv[ARGV_SIZE];
        int argc = 0;
        char *infile = NULL;
        char *outfile = NULL;
        int syntax_error = 0;
        int too_many_args = 0;
        char *token = strtok(input, " \t");

        while (token != NULL) {
            if (strcmp(token, "<") == 0) {
                /* The next word is the input file. */
                infile = strtok(NULL, " \t");

                if (infile == NULL) {
                    syntax_error = 1;
                    break;
                }
            } else if (strcmp(token, ">") == 0) {
                /* The next word is the output file. */
                outfile = strtok(NULL, " \t");

                if (outfile == NULL) {
                    syntax_error = 1;
                    break;
                }
            } else {
                if (argc >= ARGV_SIZE - 1) {
                    too_many_args = 1;
                    break;
                }

                argv[argc] = token;
                argc++;
            }

            token = strtok(NULL, " \t");
        }
        argv[argc] = NULL;

        if (syntax_error) {
            print_err(SYNTAX_ERROR);
            continue;
        }

        if (too_many_args) {
            print_err(TOO_MANY_ARGS);
            continue;
        }

        /* Ignore lines containing only spaces, tabs or redirections. */
        if (argc == 0) {
            continue;
        }

        /* Handle the exit command in the parent process. */
        if (strcmp(argv[0], "exit") == 0) {
            print_str(EXIT_ACK);
            return EXIT_SUCCESS;
        }

        /* Start the timer, then create a child process. */
        start_ns = now_ns();

        pid_t pid = fork();

        if (pid == -1) {
            print_err(FORK_ERROR);
        } else if (pid == 0) {
            /* Restore the default Ctrl+C behaviour in the child. */
            signal(SIGINT, SIG_DFL);

            /* Apply the redirections in the child only. */
            if (infile != NULL) {
                int in = open(infile, O_RDONLY);

                if (in == -1) {
                    print_str(OPEN_ERROR);
                    _exit(1);
                }

                if (dup2(in, STDIN_FILENO) == -1) {
                    print_str(OPEN_ERROR);
                    _exit(1);
                }

                close(in);
            }

            if (outfile != NULL) {
                int out = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);

                if (out == -1) {
                    print_str(OPEN_ERROR);
                    _exit(1);
                }

                if (dup2(out, STDOUT_FILENO) == -1) {
                    print_str(OPEN_ERROR);
                    _exit(1);
                }

                close(out);
            }

            /* Execute the command in the child process. */
            execvp(argv[0], argv);

            print_err(EXEC_ERROR);
            _exit(127);
        } else {
            /* Wait for the child and retrieve its status. */
            if (waitpid(pid, &status, 0) == -1) {
                print_err(WAIT_ERROR);
            } else {
                stop_ns = now_ns();

                /* If the clock fails, simply display 0 ms. */
                if (start_ns == -1 || stop_ns == -1) {
                    elapsed_ms = 0;
                } else {
                    elapsed_ms = (long)((stop_ns - start_ns) / 1000000);
                }

                has_previous_command = 1;
            }
        }
    }
}