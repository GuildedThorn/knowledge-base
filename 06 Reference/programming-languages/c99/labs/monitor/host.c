#include "command.h"
#include <stdio.h>

static void write_host(void *user, const char *text)
{
    FILE *stream = user;
    fputs(text, stream);
}

int main(void)
{
    struct monitor monitor;
    struct console console = { write_host, stdout };
    monitor_init(&monitor, console);
    int byte;
    while ((byte = getchar()) != EOF) {
        if (monitor_feed(&monitor, (unsigned char)byte)) {
            break;
        }
    }
    return ferror(stdin) || ferror(stdout) || fflush(stdout) == EOF ? 1 : 0;
}
