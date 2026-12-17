CC ?= cc
CFLAGS ?= -Wall -Wextra -Wpedantic -std=c11 -O2
BUILD_DIR := build

.PHONY: all clean

all: $(BUILD_DIR)/fork_three_times $(BUILD_DIR)/fork_parent_child \
	$(BUILD_DIR)/child_sleep $(BUILD_DIR)/child_cpu_work $(BUILD_DIR)/fork_parent \
	$(BUILD_DIR)/send_signal

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/fork_three_times: fork_three_times.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/fork_parent_child: fork_parent_child.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/child_sleep: child_sleep.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/child_cpu_work: child_cpu_work.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/fork_parent: fork_parent.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/send_signal: send_signal.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf $(BUILD_DIR)
