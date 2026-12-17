CC ?= cc
CFLAGS ?= -Wall -Wextra -Wpedantic -std=c11 -O2

FILE_SOURCES := $(wildcard c-file-operations/*.c)
MEMORY_SOURCES := $(wildcard c-memory-allocation/*.c)
PIPE_SOURCES := $(wildcard c-process-pipes/*.c)
FILE_PROGRAMS := $(patsubst c-file-operations/%.c,c-file-operations/build/%,$(FILE_SOURCES))
MEMORY_PROGRAMS := $(patsubst c-memory-allocation/%.c,c-memory-allocation/build/%,$(MEMORY_SOURCES))
PIPE_PROGRAMS := $(patsubst c-process-pipes/%.c,c-process-pipes/build/%,$(PIPE_SOURCES))

.PHONY: all hello file-operations memory-allocation process-pipes system-command \
	process-forking linking-lab clean

all: hello file-operations memory-allocation process-pipes system-command \
	process-forking linking-lab

hello: c-hello/build/hello

c-hello/build/hello: c-hello/hello.c
	mkdir -p c-hello/build
	$(CC) $(CFLAGS) -o $@ $<

c-file-operations/build c-memory-allocation/build c-process-pipes/build c-system-command/build:
	mkdir -p $@

$(FILE_PROGRAMS): c-file-operations/build/%: c-file-operations/%.c | c-file-operations/build
	$(CC) $(CFLAGS) -o $@ $<

$(MEMORY_PROGRAMS): c-memory-allocation/build/%: c-memory-allocation/%.c | c-memory-allocation/build
	$(CC) $(CFLAGS) -o $@ $<

$(PIPE_PROGRAMS): c-process-pipes/build/%: c-process-pipes/%.c | c-process-pipes/build
	$(CC) $(CFLAGS) -o $@ $<

file-operations: $(FILE_PROGRAMS)
memory-allocation: $(MEMORY_PROGRAMS)
process-pipes: $(PIPE_PROGRAMS)

system-command: c-system-command/build/ex-system

c-system-command/build/ex-system: c-system-command/ex-system.c | c-system-command/build
	$(CC) $(CFLAGS) -o $@ $<

process-forking:
	$(MAKE) -C c-process-forking CC='$(CC)' CFLAGS='$(CFLAGS)' all

linking-lab:
	$(MAKE) -C c-linking-lab CC='$(CC)' CFLAGS='$(CFLAGS)' all

clean:
	rm -rf c-hello/build c-file-operations/build c-memory-allocation/build \
		c-process-pipes/build c-system-command/build
	$(MAKE) -C c-process-forking clean
	$(MAKE) -C c-linking-lab clean
