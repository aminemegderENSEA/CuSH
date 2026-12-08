#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>

#define C_CYAN  "\033[1;36m"
#define C_GREEN "\033[1;32m"
#define C_RED   "\033[1;31m"
#define C_DIM   "\033[2m"       /* ancien gris */
#define C_RESET "\033[0m"

static int use_color = 0;

/* Affiche une chaîne avec write */
static void print_str(const char *s)
{
    write(STDOUT_FILENO, s, strlen(s));
}

/* Affiche une couleur seulement si la sortie est un terminal */
static void color(const char *c)
{
    if (use_color)
        print_str(c);
}

/* Affiche un entier positif avec write */
static void print_int(int n)
{
    char buf[12];
    int i = sizeof(buf);

    if (n == 0) {
        write(STDOUT_FILENO, "0", 1);
        return;
    }
    while (n > 0) {
        buf[--i] = '0' + (n % 10);
        n /= 10;
    }
    write(STDOUT_FILENO, buf + i, sizeof(buf) - i);
}

/* Handler de Ctrl+C : le terminal affiche déjà ^C, on ajoute le retour à la ligne */
static void sigint_handler(int sig)
{
    (void)sig;
    write(STDOUT_FILENO, "\n", 1);
}

/* Message d'au revoir en gris */
static void goodbye(void)
{
    color(C_DIM);
    print_str("Au revoir !\n");
    color(C_RESET);
}

/* Découpe cmd (modifiée par strtok), lance la commande, attend sa fin.
   Retourne le status de wait(), ou -1 si rien n'a été lancé. */
static int run_command(char *cmd)
{
    char *argv[64];
    int argc = 0;
    int status = 0;

    char *tok = strtok(cmd, " \t");
    while (tok != NULL && argc < 63) {
        argv[argc++] = tok;
        tok = strtok(NULL, " \t");
    }
    argv[argc] = NULL;

    if (argv[0] == NULL)
        return -1;

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    } else if (pid == 0) {              /* fils */
        signal(SIGINT, SIG_DFL);        /* la commande reste interruptible */
        execvp(argv[0], argv);
        perror("execvp");
        _exit(127);
    }

    while (waitpid(pid, &status, 0) == -1) {   /* père : relance si EINTR */
        if (errno != EINTR)
            return -1;
    }
    return status;
}

/* Bannière figlet : argv construit à la main */
static void banner(void)
{
    char *title[] = {"figlet", "-f", "standard", "-w", "100", "CuSH", NULL};
    pid_t pid = fork();

    if (pid == 0) {
        signal(SIGINT, SIG_DFL);
        /* stderr vers /dev/null : pas de message si figlet est absent */
        if (freopen("/dev/null", "w", stderr) == NULL)
            _exit(127);
        execvp(title[0], title);
        _exit(127);
    }
    if (pid > 0)
        while (waitpid(pid, NULL, 0) == -1 && errno == EINTR)
            ;
}

static void welcome(void)
{
    color(C_CYAN);
    banner();
    color(C_RESET);
    color(C_DIM);
    print_str("  Custom Shell - ENSEA\n"
              "  Tapez 'exit' ou Ctrl+D pour quitter\n\n");
    color(C_RESET);
}

/* Prompt : CuSH % / CuSH [exit:0] % / CuSH [sign:9] % */
static void show_prompt(int type, int val)
{
    color(C_CYAN);
    print_str("CuSH ");
    color(C_RESET);

    if (type == 1) {
        color(val == 0 ? C_GREEN : C_RED);
        print_str("[exit:");
        print_int(val);
        print_str("] ");
        color(C_RESET);
    } else if (type == 2) {
        color(C_RED);
        print_str("[sign:");
        print_int(val);
        print_str("] ");
        color(C_RESET);
    }

    color(C_CYAN);
    print_str("% ");
    color(C_RESET);
}

int main(void)
{
    char input[256];
    ssize_t n;

    /* 0 = rien, 1 = exit, 2 = signal */
    int last_type = 0;
    int last_val = 0;

    use_color = isatty(STDOUT_FILENO);

    /* Ctrl+C : handler sans SA_RESTART pour que read soit interrompu */
    struct sigaction sa;
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    welcome();

    while (1) {
        show_prompt(last_type, last_val);

        n = read(STDIN_FILENO, input, sizeof(input) - 1);

        if (n == -1) {
            if (errno == EINTR)         /* Ctrl+C : on réaffiche le prompt */
                continue;
            perror("read");
            break;
        }
        if (n == 0) {                   /* Ctrl+D */
            write(STDOUT_FILENO, "\n", 1);
            goodbye();
            break;
        }

        input[n] = '\0';
        input[strcspn(input, "\n")] = '\0';

        if (input[0] == '\0')           /* ligne vide */
            continue;

        if (strcmp(input, "exit") == 0) {
            goodbye();
            break;
        }

        int status = run_command(input);
        if (status == -1)               /* rien lancé */
            continue;

        if (WIFEXITED(status)) {
            last_type = 1;
            last_val = WEXITSTATUS(status);
        } else if (WIFSIGNALED(status)) {
            last_type = 2;
            last_val = WTERMSIG(status);
        }
    }

    return 0;
}