# Toolchain and flags
CC       := gcc
CFLAGS   := -Wall -Wextra -pedantic -g
LDFLAGS  :=
LDLIBS   := -lm -lcunit

# Directories
SRC_DIR  := src
OBJ_DIR  := obj
TEST_DIR := test
DEMO_DIR := demo/inlupp2_ref_count

# File sources
SRC_FILES   := $(wildcard $(SRC_DIR)/*.c)
REFMEM_OBJ  := $(OBJ_DIR)/refmem.o

# Tests: compile all test sources in tests/ into a single test binary
TEST_SOURCES := $(wildcard $(TEST_DIR)/*.c)
TEST_BIN     := runtests

# Demo: compile sources in demo/
DEMO_SOURCES := $(wildcard $(DEMO_DIR)/*.c)
DEMO_BIN := rundemo

# Derived object lists
OBJS        := $(SRC_FILES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
TEST_OBJS   := $(TEST_SOURCES:$(TEST_DIR)/%.c=$(OBJ_DIR)/%.test.o)
DEMO_OBJS   := $(DEMO_SOURCES:$(DEMO_DIR)/%.c=$(OBJ_DIR)/%.demo.o)

# Library build (src/lib)
LIB_DIR     := $(SRC_DIR)/lib
LIB_SRCS    := $(wildcard $(LIB_DIR)/*.c)
LIB_OBJS    := $(patsubst $(LIB_DIR)/%.c,$(OBJ_DIR)/lib_%.o,$(LIB_SRCS))
LIB_ARCHIVE := refmem.o

# Coverage flags
COVERAGE_CFLAGS := -fprofile-arcs -ftest-coverage
COVERAGE_LDFLAGS := -fprofile-arcs -ftest-coverage

$(OBJ_DIR)/lib_%.o: $(LIB_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

.PHONY: lib
lib: $(OBJ_DIR) $(LIB_OBJS)
	ar rcs $(LIB_ARCHIVE) $(LIB_OBJS)
	@echo "Created $(LIB_ARCHIVE)"


# Default target
.PHONY: all
all: compiles

# Ensure obj directory exists
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compile all src files into obj/*.o and also produce obj/refmem.o
.PHONY: compiles
compiles: $(OBJ_DIR) $(OBJS)
	@if [ -n "$(OBJS)" ]; then \
		cp $(firstword $(OBJS)) $(REFMEM_OBJ); \
		echo "Built objects: $(OBJS)"; \
		echo "Created $(REFMEM_OBJ)"; \
	else \
		echo "No source files found in '$(SRC_DIR)'"; \
	fi

# Pattern rules for building objects
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.test.o: $(TEST_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.demo.o: $(DEMO_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: test
test: compiles $(LIB_OBJS) $(TEST_OBJS)
	@if [ -n "$(TEST_OBJS)" ]; then \
		$(CC) $(CFLAGS) $(OBJS) $(LIB_OBJS) $(TEST_OBJS) $(LDFLAGS) $(LDLIBS) -o $(TEST_BIN); \
		echo "Running $(TEST_BIN)..."; \
		./$(TEST_BIN); \
	else \
		echo "No test sources found in '$(TEST_DIR)'"; \
	fi

.PHONY: memtest
memtest: compiles $(LIB_OBJS) $(TEST_OBJS)
	@if [ -n "$(TEST_OBJS)" ]; then \
		$(CC) $(CFLAGS) $(OBJS) $(LIB_OBJS) $(TEST_OBJS) $(LDFLAGS) $(LDLIBS) -o $(TEST_BIN); \
		echo "Running $(TEST_BIN) under Valgrind..."; \
		valgrind --leak-check=full --show-leak-kinds=all ./$(TEST_BIN); \
	else \
		echo "No test sources found in '$(TEST_DIR)'"; \
	fi

.PHONY: coverage
coverage: 
	@echo "Building with coverage flags:"
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) $(COVERAGE_CFLAGS)" \
			LDFLAGS="$(LDFLAGS) $(COVERAGE_LDFLAGS)" \
			test
	@echo "Generating coverage report"
	@gcov -b -o $(OBJ_DIR) \
		$(SRC_DIR)/ref_count.c \
		$(SRC_DIR)/memory_space.c 

.PHONY: demo
demo: compiles
	$(MAKE) -C demo/inlupp2_ref_count webstore_main
	cp demo/inlupp2_ref_count/webstore_main ./rundemo
	@echo "Built demo executable: rundemo"

.PHONY: clean
clean:
	rm -rf $(OBJ_DIR) $(TEST_BIN) $(DEMO_BIN) $(REFMEM_OBJ)
	rm -f *.gcno *.gcda *.gcov
	rm -f obj rundemo
	rm -f obj refmem.o
	find demo/inlupp2_ref_count -name "*.o" -delete
	rm -f obj demo/inlupp2_ref_count/webstore_main
	@echo "Cleaned build artifacts."

.PHONY: webstore_main webstore_test mem_ui_test run_webstore_main run_webstore_test run_mem_ui_test

webstore_main:
	$(MAKE) -C demo/inlupp2_ref_count webstore_main

webstore_test:
	$(MAKE) -C demo/inlupp2_ref_count webstore_test

mem_ui_test:
	$(MAKE) -C demo/inlupp2_ref_count mem_ui_test

run_webstore_main:
	$(MAKE) -C demo/inlupp2_ref_count run_webstore_main

run_webstore_test:
	$(MAKE) -C demo/inlupp2_ref_count run_webstore_test

run_mem_ui_test:
	$(MAKE) -C demo/inlupp2_ref_count mem_ui_test