.DEFAULT_GOAL := all
CC = cc
BUILD ?= build
CPPFLAGS += -Iinclude
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -g3 -Og

.PHONY: all test sanitize release
all: $(BUILD)/number

$(BUILD):
	mkdir -p $@

$(BUILD)/number.o: src/number.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/main.o: src/main.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/test_number.o: tests/test_number.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/number: $(BUILD)/main.o $(BUILD)/number.o
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD)/test_number: $(BUILD)/test_number.o $(BUILD)/number.o
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

test: $(BUILD)/test_number
	./$(BUILD)/test_number

sanitize:
	$(MAKE) BUILD=build/sanitize CFLAGS='-std=c99 -Wall -Wextra -Wpedantic -g3 -O1 -fno-omit-frame-pointer -fsanitize=address,undefined' LDFLAGS='-fsanitize=address,undefined' all test

release:
	$(MAKE) BUILD=build/release CFLAGS='-std=c99 -Wall -Wextra -Wpedantic -g -O2' all test

-include $(wildcard $(BUILD)/*.d)
