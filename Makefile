CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude
BUILD_DIR := build
SRC_DIR := src
TEST_DIR := tests
SRC_FILES := $(wildcard $(SRC_DIR)/*.c) $(wildcard $(SRC_DIR)/*/*.c)
TEST_FILES := $(wildcard $(TEST_DIR)/*_test.c)
# 测试编译需排除 src/main.c，避免与 CuTest 的 main 冲突
TEST_SRC_FILES := $(filter-out $(SRC_DIR)/main.c,$(SRC_FILES))
HEADER_FILES := $(wildcard include/*.h) $(wildcard include/*/*.h)

.PHONY: all clean tests format tools docs

all: $(BUILD_DIR)/flyc

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/flyc: $(SRC_FILES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_FILES) -o $@

$(BUILD_DIR)/tests: $(TEST_SRC_FILES) $(TEST_FILES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I Cutest $(TEST_FILES) Cutest/CuTest.c $(TEST_SRC_FILES) -o $@

tools: $(BUILD_DIR)/validate_viz_csv

$(BUILD_DIR)/validate_viz_csv: tools/validate_viz_csv.c src/viz.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) tools/validate_viz_csv.c src/viz.c -o $@

clean:
	rm -rf $(BUILD_DIR)

format:
	clang-format -i $(SRC_FILES) $(HEADER_FILES) $(TEST_FILES)

tests: $(BUILD_DIR)/tests
	$(BUILD_DIR)/tests

docs:
	@sh -c 'if command -v doxygen >/dev/null 2>&1; then \
		echo "[docs] generating API docs into docs/api ..."; \
		doxygen Doxyfile; \
	else \
		echo "[docs] doxygen not found; skipping docs."; \
	fi'
