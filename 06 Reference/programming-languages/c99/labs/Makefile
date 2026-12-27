.DEFAULT_GOAL := all
CONCORD_DIR ?= ../concord
CC = cc
BUILD ?= build
CPPFLAGS += -Ilibrary
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Werror -g -Og
PROGRAMS = hello values choices loops functions arrays pointers records input allocation files
BINARIES = $(addprefix $(BUILD)/,$(PROGRAMS))

.PHONY: all test sanitize release kernel kernel-test
all: $(BINARIES) $(BUILD)/ring-demo $(BUILD)/ring-test $(BUILD)/vector-test $(BUILD)/minish $(BUILD)/monitor

$(BUILD):
	mkdir -p $@

# Optional network lab; build Concord separately before invoking this target.
.PHONY: concord
concord: $(BUILD)/concord-ping

$(BUILD)/concord-ping: concord/ping.c $(CONCORD_DIR)/lib/libdiscord.a | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -I$(CONCORD_DIR)/include -I$(CONCORD_DIR)/core -I$(CONCORD_DIR)/gencodecs $< $(CONCORD_DIR)/lib/libdiscord.a $(LDFLAGS) -pthread -lcurl $(LDLIBS) -o $@

$(BUILD)/%: beginner/%.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/ring.o: library/ring.c library/ring.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC -c $< -o $@

$(BUILD)/libring.a: $(BUILD)/ring.o
	$(AR) rcs $@ $^

$(BUILD)/libring.so: $(BUILD)/ring.o
	$(CC) -shared $(LDFLAGS) $^ -o $@

$(BUILD)/ring-demo: library/demo.c library/ring.h $(BUILD)/libring.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(BUILD)/libring.a $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/ring-shared: library/demo.c library/ring.h $(BUILD)/libring.so
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -L$(BUILD) -lring -Wl,-rpath,'$$ORIGIN' $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/ring-test: library/test_ring.c library/ring.h $(BUILD)/libring.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(BUILD)/libring.a $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/minish: shell/minish.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/vector-test: library/test_vector.c library/vector.c library/vector.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) library/test_vector.c library/vector.c $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/monitor: monitor/host.c monitor/command.c monitor/command.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) monitor/host.c monitor/command.c $(LDFLAGS) $(LDLIBS) -o $@

test: all $(BUILD)/ring-shared
	python3 check.py $(BUILD)

sanitize:
	$(MAKE) BUILD=build/sanitize CFLAGS='-std=c99 -Wall -Wextra -Wpedantic -Werror -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined' LDFLAGS='-fsanitize=address,undefined' test

release:
	$(MAKE) BUILD=build/release CFLAGS='-std=c99 -Wall -Wextra -Wpedantic -Werror -g -O2' test

kernel:
	$(MAKE) -C kernel

kernel-test: kernel
	python3 kernel/check_boot.py
