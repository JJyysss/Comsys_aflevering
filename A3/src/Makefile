# for native compilation (remove later)
PYTHON = python3
CC = gcc
CFLAGS = -Wall -Wextra -g

# RISC-V cross-compilation
RISCV_CC = riscv-none-elf-gcc
RISCV_OBJDUMP = riscv-none-elf-objdump

RISCV_CFLAGS = -march=rv32im -mabi=ilp32 -O1 \
               -fno-tree-loop-distribute-patterns -I.

RISCV_LDFLAGS = -static -nostartfiles -nostdlib

.PHONY: all clean

all: interpreter

interpreter: interpreter.c tests/verification_tests.c tests/jit_verification_tests.c Makefile
	$(CC) $(CFLAGS) interpreter.c -o interpreter

%.elf: %.c lib.c lib.h Makefile
	$(RISCV_CC) $(RISCV_CFLAGS) $< lib.c $(RISCV_LDFLAGS) -o $@

%.dis: %.elf Makefile
	$(RISCV_OBJDUMP) -s -w $< > $@
	$(RISCV_OBJDUMP) -S $< >> $@

hello.elf: tests/hello.c lib.c lib.h Makefile
	$(RISCV_CC) $(RISCV_CFLAGS) $< lib.c $(RISCV_LDFLAGS) -o $@

clean:
	rm -rf interpreter interpreter.dSYM *.elf *.dis
