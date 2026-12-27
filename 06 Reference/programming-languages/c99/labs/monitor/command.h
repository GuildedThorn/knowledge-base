#ifndef COURSE_COMMAND_H
#define COURSE_COMMAND_H

#include <stddef.h>

struct console {
    void (*write)(void *user, const char *text);
    void *user;
};

struct monitor {
    char line[128];
    size_t used;
    int rejected;
    int after_cr;
    struct console output;
};

/* Caller supplies valid objects and a non-NULL output callback. */
void monitor_init(struct monitor *monitor, struct console output);
/* Feed one byte (0..255); return 1 only for a completed 'quit' command. */
int monitor_feed(struct monitor *monitor, unsigned char byte);

#endif
