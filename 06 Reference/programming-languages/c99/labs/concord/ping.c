#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "discord.h"

static void on_message(struct discord *client,
                       const struct discord_message *event)
{
    if (!event->author || event->author->bot || !event->content)
        return;
    if (strcmp(event->content, "!ping") != 0)
        return;

    struct discord_create_message reply = { .content = "pong" };
    discord_create_message(client, event->channel_id, &reply, NULL);
}

int main(void)
{
    const char *token = getenv("DISCORD_BOT_TOKEN");
    if (!token || !*token) {
        fputs("Set DISCORD_BOT_TOKEN before running this lab.\n", stderr);
        return EXIT_FAILURE;
    }
    if (ccord_global_init() != CCORD_OK) {
        fputs("Concord initialization failed.\n", stderr);
        return EXIT_FAILURE;
    }
    struct discord *client = discord_init(token);
    if (!client) {
        fputs("Discord client initialization failed.\n", stderr);
        ccord_global_cleanup();
        return EXIT_FAILURE;
    }
    discord_add_intents(client, DISCORD_GATEWAY_MESSAGE_CONTENT);
    discord_set_on_message_create(client, on_message);
    CCORDcode result = discord_run(client);
    discord_cleanup(client);
    ccord_global_cleanup();
    return result == CCORD_OK ? EXIT_SUCCESS : EXIT_FAILURE;
}
