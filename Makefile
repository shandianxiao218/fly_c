CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude
BUILD_DIR := build
SRC_DIR := src
TEST_DIR := tests
SRC_FILES := $(wildcard $(SRC_DIR)/*.c)
TEST_FILES := $(wildcard $(TEST_DIR)/*_test.c)

.PHONY: all clean tests format

all: $(BUILD_DIR)/flyc

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/flyc: $(SRC_FILES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_FILES) -o $@

$(BUILD_DIR)/tests: $(SRC_FILES) $(TEST_FILES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I Cutest $(TEST_FILES) Cutest/CuTest.c $(SRC_FILES) -o $@

clean:
	rm -rf $(BUILD_DIR)

format:
	clang-format -i $(SRC_FILES) include/*.h $(TEST_FILES)

tests: $(BUILD_DIR)/tests
	$(BUILD_DIR)/tests
