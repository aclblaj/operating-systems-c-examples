CC ?= cc
AR ?= ar
CFLAGS ?= -Wall -Wextra -Wpedantic -std=c11 -O2
CPPFLAGS ?=
BUILD_DIR := build
LIB_SOURCES := arithmetic_basic.c arithmetic_extra.c
LIB_OBJECTS := $(BUILD_DIR)/arithmetic_basic.o $(BUILD_DIR)/arithmetic_extra.o

.PHONY: all clean inline separate static shared

all: inline separate static shared

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/demo_inline: demo_inline.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/arithmetic_basic.o: arithmetic_basic.c arithmetic.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/arithmetic_extra.o: arithmetic_extra.c arithmetic.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/libarithmetic.a: $(LIB_OBJECTS)
	$(AR) rcs $@ $^

$(BUILD_DIR)/libarithmetic.so: $(LIB_SOURCES) arithmetic.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC -shared -o $@ $(LIB_SOURCES)

$(BUILD_DIR)/demo_direct_link: demo_direct_link.c $(LIB_SOURCES) arithmetic.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ demo_direct_link.c $(LIB_SOURCES)

$(BUILD_DIR)/demo_static_library: demo_direct_link.c $(BUILD_DIR)/libarithmetic.a arithmetic.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ demo_direct_link.c $(BUILD_DIR)/libarithmetic.a

$(BUILD_DIR)/demo_shared_library: demo_shared_library.c $(BUILD_DIR)/libarithmetic.so arithmetic.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ demo_shared_library.c -L$(BUILD_DIR) -larithmetic -Wl,-rpath,'$$ORIGIN'

inline: $(BUILD_DIR)/demo_inline
separate: $(BUILD_DIR)/demo_direct_link
static: $(BUILD_DIR)/demo_static_library
shared: $(BUILD_DIR)/demo_shared_library

clean:
	rm -rf $(BUILD_DIR)
