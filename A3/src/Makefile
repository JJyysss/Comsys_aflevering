# for native compilation (remove later)
PYTHON = python3
CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: interpreter

interpreter: interpreter.c tests/verification_tests.c Makefile
	$(CC) $(CFLAGS) interpreter.c -o interpreter

%.elf: %.c lib.c Makefile
	$(PYTHON) ./gcc.py -O1 $< lib.c -o $@

%.dis: %.elf Makefile
	$(PYTHON) ./objdump.py -s -w $< > $@
	$(PYTHON) ./objdump.py -S $< >> $@

clean:
	rm -rf interpreter interpreter.dSYM *.elf *.dis

# for cross-compilation (uncomment later)
#PYTHON = python3 # or just 'python' on some platforms

#%.elf: %.c lib.c Makefile
	#$(PYTHON) ./gcc.py -O1 $< lib.c -o $@

#%.dis: %.elf Makefile
	#$(PYTHON) ./objdump.py -s -w $< > $@
	#$(PYTHON) ./objdump.py -S $< >> $@
