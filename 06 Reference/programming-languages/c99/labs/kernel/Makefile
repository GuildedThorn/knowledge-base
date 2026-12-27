.DEFAULT_GOAL := all
CLANG ?= clang
LD_LLD ?= ld.lld
TARGET = --target=riscv64-unknown-elf -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany -mno-relax
CFLAGS = $(TARGET) -std=c99 -Wall -Wextra -Wpedantic -Werror -g -O1 -ffreestanding -fno-builtin -fno-stack-protector -fno-pic -fno-pie -mno-save-restore -I../monitor
OBJECTS = build/entry.o build/switch.o build/kernel.o build/command.o

.PHONY: all run debug
all: build/kernel.elf

build:
	mkdir -p $@

build/entry.o: entry.S | build
	$(CLANG) $(TARGET) -g -c $< -o $@

build/switch.o: switch.S | build
	$(CLANG) $(TARGET) -g -c $< -o $@

build/kernel.o: kernel.c ../monitor/command.h | build
	$(CLANG) $(CFLAGS) -c $< -o $@

build/command.o: ../monitor/command.c ../monitor/command.h | build
	$(CLANG) $(CFLAGS) -c $< -o $@

build/kernel.elf: $(OBJECTS) linker.ld
	$(LD_LLD) -T linker.ld --no-relax -Map=build/kernel.map $(OBJECTS) -o $@

run: all
	qemu-system-riscv64 -machine virt -smp 1 -m 128M -nographic -bios none -kernel build/kernel.elf

debug: all
	qemu-system-riscv64 -machine virt -smp 1 -m 128M -nographic -bios none -kernel build/kernel.elf -S -s
