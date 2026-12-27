---
summary: Concord C99 Discord library reference, build workflow, and API reading path.
status: active
tags: [reference, programming, c99, discord, concord, index]
private: false
---

# Concord - C Discord API Library

## Start here

Concord provides asynchronous Discord API access from C99. Use this section after studying structs, pointers, callbacks, and library linking in the [[06 Reference/programming-languages/c99/c99-index|C99 learning guide]].

- [Developer documentation](https://cogmasters.github.io/concord-dev-docs/index.html) — primary reference for this section; reviewed 2026-11-12.
- [Source repository](https://github.com/cogmasters/concord)
- [Upstream examples](https://github.com/cogmasters/concord/tree/master/examples)

## Build workflow

The documentation requires libcurl 7.56.1 or newer with SSL support, plus a C compiler, Make, and Git.

```sh
git clone https://github.com/cogmasters/concord.git
cd concord
make
make examples
```

Install headers and libraries with `make install` when appropriate for your environment; `PREFIX` selects the destination. An installed-library consumer uses:

```sh
gcc -std=c99 myBot.c -o myBot -pthread -ldiscord -lcurl
```

These are upstream commands, not a locally verified build.

## API reading path

| Topic | Entry points |
|---|---|
| Client setup | `discord_init`, `discord_config_init` |
| Gateway lifecycle | `discord_set_on_ready`, `discord_run` |
| Slash commands | `discord_create_guild_application_command`, `discord_set_on_interaction_create` |
| Interaction replies | `discord_create_interaction_response` |
| Message callbacks | `discord_set_on_message_create`, `discord_create_message` |
| Event subscriptions | `discord_add_intents` |

Start with the documentation's guild `/ping` example, supplying a real guild ID. The message-command example also subscribes to `DISCORD_GATEWAY_MESSAGE_CONTENT`.

## Configuration and debugging

`discord_config_init` loads bot configuration without recompilation. Keep real tokens outside this vault. The upstream configuration sample contains comments; remove them when preparing strict JSON.

Use `make debug` for a debug build and GDB for crash backtraces. Upstream labels `make voice` experimental and not production-ready.

## Practice

- [[06 Reference/programming-languages/c99/labs/README#Optional Concord Discord bot|Runnable lab: !ping bot]] — source in `c99/labs/concord/ping.c`, with an optional `make concord` target.

1. Trace the `/ping` example from client initialization through callback registration to the interaction response.
2. Identify which struct owns each value and check the matching API documentation before retaining callback data.
3. Record the Concord revision, compiler, build command, and observed result when testing your own bot.

## Related

- [[01 Maps/Programming Languages Map]]
- [[06 Reference/programming-languages/programming-languages-index|Programming Languages - Index]]
- [[06 Reference/programming-languages/c99/builds-and-libraries|C99 builds and libraries]]
