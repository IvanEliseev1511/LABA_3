CC = gcc
CFLAGS = -std=c11 -O2 -Iinclude

BUILD_DIR = build
TARGET = $(BUILD_DIR)/lab3.exe
BENCHMARK = $(BUILD_DIR)/benchmark.exe
DLL = $(BUILD_DIR)/liblab3.dll
IMPORT_LIB = $(BUILD_DIR)/liblab3.dll.a

LIB_OBJECTS = $(BUILD_DIR)/house.o \
              $(BUILD_DIR)/stack.o \
              $(BUILD_DIR)/cli.o \
              $(BUILD_DIR)/generation.o \
              $(BUILD_DIR)/csv.o \
              $(BUILD_DIR)/print_table.o \
              $(BUILD_DIR)/sortings.o

MAIN_OBJECT = $(BUILD_DIR)/main.o

TEST_HOUSE = $(BUILD_DIR)/test_house.exe
TEST_STACK = $(BUILD_DIR)/test_stack.exe
TEST_CLI = $(BUILD_DIR)/test_cli.exe
TEST_GENERATION = $(BUILD_DIR)/test_generation.exe
TEST_CSV = $(BUILD_DIR)/test_csv.exe
TEST_PRINT_TABLE = $(BUILD_DIR)/test_print_table.exe
TEST_SORTINGS = $(BUILD_DIR)/test_sortings.exe

.PHONY: all test benchmark clean

all: $(TARGET)

$(BUILD_DIR):
	if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

$(BUILD_DIR)/%.o: src/%.c include/house.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/stack.o: include/stack.h

$(BUILD_DIR)/cli.o: include/cli.h

$(BUILD_DIR)/generation.o: include/generation.h include/stack.h

$(BUILD_DIR)/csv.o: include/csv.h include/stack.h

$(BUILD_DIR)/print_table.o: include/print_table.h include/stack.h

$(BUILD_DIR)/sortings.o: include/sortings.h include/stack.h

$(MAIN_OBJECT): include/cli.h include/generation.h include/csv.h include/print_table.h include/sortings.h include/stack.h

$(DLL): $(LIB_OBJECTS)
	$(CC) -shared -o $@ $^ -Wl,--out-implib,$(IMPORT_LIB)

$(TARGET): $(MAIN_OBJECT) $(DLL)
	$(CC) $(MAIN_OBJECT) -L$(BUILD_DIR) -llab3 -o $@

$(TEST_HOUSE): tests/test_house.c include/house.h $(DLL)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -llab3 -o $@

$(TEST_STACK): tests/test_stack.c include/stack.h include/house.h $(DLL)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -llab3 -o $@

$(TEST_CLI): tests/test_cli.c include/cli.h $(DLL)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -llab3 -o $@

$(TEST_GENERATION): tests/test_generation.c include/generation.h include/stack.h include/house.h $(DLL)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -llab3 -o $@

$(TEST_CSV): tests/test_csv.c include/csv.h include/stack.h include/house.h $(DLL)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -llab3 -o $@

$(TEST_PRINT_TABLE): tests/test_print_table.c include/print_table.h include/stack.h include/house.h $(DLL)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -llab3 -o $@

$(TEST_SORTINGS): tests/test_sortings.c include/sortings.h include/stack.h include/house.h $(DLL)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -llab3 -o $@

test: $(TEST_HOUSE) $(TEST_STACK) $(TEST_CLI) $(TEST_GENERATION) $(TEST_CSV) $(TEST_PRINT_TABLE) $(TEST_SORTINGS)
	$(subst /,\,$(TEST_HOUSE))
	$(subst /,\,$(TEST_STACK))
	$(subst /,\,$(TEST_CLI))
	$(subst /,\,$(TEST_GENERATION))
	$(subst /,\,$(TEST_CSV))
	$(subst /,\,$(TEST_PRINT_TABLE))
	$(subst /,\,$(TEST_SORTINGS))

$(BENCHMARK): benchmark/benchmark.c include/generation.h include/sortings.h include/stack.h include/house.h $(DLL)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -llab3 -o $@

benchmark: $(BENCHMARK)
	$(subst /,\,$(BENCHMARK))

clean:
	if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
	if exist *.gcov del /q *.gcov
	if exist *.gcda del /q *.gcda
	if exist *.gcno del /q *.gcno
