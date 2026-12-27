#include "command.h"

static int same(const char *left, const char *right)
{
    while (*left != '\0' && *left == *right) {
        ++left;
        ++right;
    }
    return *left == *right;
}

static void say(struct monitor *monitor, const char *text)
{
    monitor->output.write(monitor->output.user, text);
}

static int dispatch(struct monitor *monitor)
{
    char *args[9]; /* eight words plus a NULL sentinel */
    size_t count = 0;
    char *p = monitor->line;
    while (*p != '\0') {
        if (*p == ' ' || *p == '\t') {
            ++p;
            continue;
        }
        if (count == 8) {
            say(monitor, "error: too many arguments\n");
            return 0;
        }
        args[count++] = p;
        while (*p != '\0' && *p != ' ' && *p != '\t') {
            if (*p == '\'' || *p == '"' || *p == '\\' || *p == '|') {
                say(monitor, "error: unsupported syntax\n");
                return 0;
            }
            ++p;
        }
        if (*p != '\0') {
            *p++ = '\0';
        }
    }
    args[count] = NULL;
    if (count == 0) {
        return 0;
    }
    if (same(args[0], "help")) {
        say(monitor, "commands: help version echo quit\n");
    } else if (same(args[0], "version")) {
        say(monitor, "C99 monitor 1\n");
    } else if (same(args[0], "echo")) {
        for (size_t i = 1; i < count; ++i) {
            if (i != 1) {
                say(monitor, " ");
            }
            say(monitor, args[i]);
        }
        say(monitor, "\n");
    } else if (same(args[0], "quit") && count == 1) {
        say(monitor, "bye\n");
        return 1;
    } else {
        say(monitor, "error: unknown command or arguments\n");
    }
    return 0;
}

void monitor_init(struct monitor *monitor, struct console output)
{
    monitor->used = 0;
    monitor->rejected = 0;
    monitor->after_cr = 0;
    monitor->output = output;
}

int monitor_feed(struct monitor *monitor, unsigned char byte)
{
    if (byte == '\n' && monitor->after_cr) {
        monitor->after_cr = 0;
        return 0;
    }
    monitor->after_cr = byte == '\r';
    if (byte == '\r' || byte == '\n') {
        int done = 0;
        monitor->line[monitor->used] = '\0';
        if (monitor->rejected) {
            say(monitor, "error: line rejected\n");
        } else {
            done = dispatch(monitor);
        }
        monitor->used = 0;
        monitor->rejected = 0;
        return done;
    }
    if ((byte == 8 || byte == 127) && !monitor->rejected) {
        if (monitor->used != 0) {
            --monitor->used;
        }
    } else if ((byte < 32 && byte != '\t') || byte > 126 ||
               monitor->used == sizeof monitor->line - 1) {
        monitor->rejected = 1;
    } else if (!monitor->rejected) {
        monitor->line[monitor->used++] = (char)byte;
    }
    return 0;
}
