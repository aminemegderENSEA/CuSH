#ifndef FCT_H
#define FCT_H

#include <stddef.h>

/* Maximum number of characters read from the terminal. */
#define INPUT_SIZE 256

/* Maximum number of command arguments. */
#define ARGV_SIZE 64

/* Return codes of read_line(). */
#define READ_ERROR    (-1)
#define READ_EOF      (-2)
#define READ_TOO_LONG (-3)

/* Messages displayed by the shell (defined in fct.c). */
extern const char WELCOME_MESSAGE[];
extern const char EXIT_MESSAGE[];
extern const char EXIT_ACK[];
extern const char SHELL_PROMPT[];
extern const char EXIT_PROMPT[];
extern const char SIGNAL_PROMPT[];
extern const char PROMPT_END[];
extern const char PROMPT_SEPARATOR[];
extern const char NEW_LINE[];
extern const char FORK_ERROR[];
extern const char EXEC_ERROR[];
extern const char WAIT_ERROR[];
extern const char SYNTAX_ERROR[];
extern const char OPEN_ERROR[];
extern const char LINE_TOO_LONG[];
extern const char TOO_MANY_ARGS[];

int print_str(const char *s);
int print_err(const char *s);
int display_number(long number);
int display_welcome_msg(void);
int display_prompt(int status, int has_previous_command, long elapsed_ms);
int read_line(char *buf, size_t size);
long long now_ns(void);

#endif