#define _POSIX_C_SOURCE 200809L
#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

/* Teaching shell: words, one pipe, parent builtins. No quoting, expansion,
 * redirection, background jobs, or job control. Limits are deliberate.
 */
enum { LINE_SIZE = 256, TOKEN_COUNT = 32 };

static int read_line(char *line, size_t capacity)
{
    size_t used = 0;
    int bad = 0;
    int c;
    while ((c = getchar()) != EOF && c != '\n') {
        if (c == 0 || (iscntrl((unsigned char)c) && c != '\t') || used + 1 >= capacity) {
            bad = 1;
        } else if (!bad) {
            line[used++] = (char)c;
        }
    }
    line[used] = '\0';
    if (ferror(stdin)) {
        return -2;
    }
    if (bad) {
        return -1;
    }
    return c == EOF && used == 0 ? 0 : 1;
}

static int tokenize(char *line, char **tokens)
{
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        if (*p == ' ' || *p == '\t') {
            ++p;
            continue;
        }
        if (count == TOKEN_COUNT - 1) {
            return -1;
        }
        if (*p == '|') {
            tokens[count++] = "|";
            ++p;
            continue;
        }
        tokens[count++] = p;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '|') {
            if (strchr("\"'\\<>;&$`()", *p) != NULL) {
                return -1;
            }
            ++p;
        }
        if (*p == '|') {
            *p++ = '\0';
            if (count == TOKEN_COUNT - 1) {
                return -1;
            }
            tokens[count++] = "|";
        } else if (*p != '\0') {
            *p++ = '\0';
        }
    }
    tokens[count] = NULL;
    return count;
}

static int is_builtin(const char *name)
{
    return strcmp(name, "cd") == 0 || strcmp(name, "exit") == 0 ||
           strcmp(name, "help") == 0;
}

static int wait_for(pid_t pid)
{
    int status;
    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) {
            perror("waitpid");
            return 1;
        }
    }
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    return WIFSIGNALED(status) ? 128 + WTERMSIG(status) : 1;
}

static void execute(char **argv)
{
    execvp(argv[0], argv);
    perror(argv[0]);
    _exit(127);
}

static int run(char **left, char **right)
{
    int descriptors[2];
    if (right == NULL) {
        pid_t child = fork();
        if (child < 0) {
            perror("fork");
            return 1;
        }
        if (child == 0) {
            execute(left);
        }
        return wait_for(child);
    }
    if (pipe(descriptors) < 0) {
        perror("pipe");
        return 1;
    }
    pid_t first = fork();
    if (first < 0) {
        perror("fork");
        close(descriptors[0]);
        close(descriptors[1]);
        return 1;
    }
    if (first == 0) {
        if (dup2(descriptors[1], STDOUT_FILENO) < 0) {
            perror("dup2");
            _exit(1);
        }
        close(descriptors[0]);
        close(descriptors[1]);
        execute(left);
    }
    pid_t second = fork();
    if (second == 0) {
        if (dup2(descriptors[0], STDIN_FILENO) < 0) {
            perror("dup2");
            _exit(1);
        }
        close(descriptors[0]);
        close(descriptors[1]);
        execute(right);
    }
    close(descriptors[0]);
    close(descriptors[1]);
    if (second < 0) {
        perror("fork");
        kill(first, SIGTERM);
        (void)wait_for(first);
        return 1;
    }
    (void)wait_for(first);
    return wait_for(second);
}

int main(void)
{
    char line[LINE_SIZE];
    char *tokens[TOKEN_COUNT];
    int last_status = 0;
    /* stdin/stdout/stderr must be open, as in a normal terminal/session. */
    for (;;) {
        if (isatty(STDIN_FILENO)) {
            fputs("minish> ", stdout);
            fflush(stdout);
        }
        int result = read_line(line, sizeof line);
        if (result == 0) {
            return last_status;
        }
        if (result < 0) {
            fputs("error: input rejected\n", stderr);
            if (result == -2) {
                return 1;
            }
            last_status = 2;
            continue;
        }
        int count = tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        int separator = -1;
        int bad = count < 0;
        for (int i = 0; i < count; ++i) {
            if (strcmp(tokens[i], "|") == 0) {
                if (separator >= 0 || i == 0 || i == count - 1) {
                    bad = 1;
                }
                separator = i;
            }
        }
        if (bad || (separator >= 0 &&
            (is_builtin(tokens[0]) || is_builtin(tokens[separator + 1])))) {
            fputs("error: unsupported syntax\n", stderr);
            last_status = 2;
            continue;
        }
        if (separator >= 0) {
            tokens[separator] = NULL;
            last_status = run(tokens, tokens + separator + 1);
        } else if (strcmp(tokens[0], "exit") == 0) {
            if (count != 1) {
                fputs("usage: exit\n", stderr);
                last_status = 2;
            } else {
                return last_status;
            }
        } else if (strcmp(tokens[0], "help") == 0) {
            puts("builtins: help cd PATH exit; syntax: words [| words]");
            last_status = 0;
        } else if (strcmp(tokens[0], "cd") == 0) {
            if (count != 2) {
                fputs("usage: cd PATH\n", stderr);
                last_status = 2;
            } else if (chdir(tokens[1]) < 0) {
                perror("cd");
                last_status = 1;
            } else {
                last_status = 0;
            }
        } else {
            last_status = run(tokens, NULL);
        }
    }
}
