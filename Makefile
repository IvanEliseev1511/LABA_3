CC = gcc
CFLAGS = -std=c11 -O2 -Iinclude

BUILD_DIR = build
TARGET = $(BUILD_DIR)/lab3.exe
DLL = $(BUILD_DIR)/liblab3.dll
IMPORT_LIB = $(BUILD_DIR)/liblab3.dll.a

LIB_OBJECTS = $(BUILD_DIR)/house.o \
              $(BUILD_DIR)/stack.o \
              $(BUILD_DIR)/cli.o \
              $(BUILD_DIR)/generation.o

MAIN_OBJECT = $(BUILD_DIR)/main.o

TEST_HOUSE = $(BUILD_DIR)/test_house.exe
TEST_STACK = $(BUILD_DIR)/test_stack.exe
TEST_CLI = $(BUILD_DIR)/test_cli.exe
TEST_GENERATION = $(BUILD_DIR)/test_generation.exe

.PHONY: all test clean

all: $(TARGET)

$(BUILD_DIR):
	if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

$(BUILD_DIR)/%.o: src/%.c include/house.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/stack.o: include/stack.h

$(BUILD_DIR)/cli.o: include/cli.h

$(BUILD_DIR)/generation.o: include/generation.h include/stack.h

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

test: $(TEST_HOUSE) $(TEST_STACK) $(TEST_CLI) $(TEST_GENERATION)
	$(subst /,\,$(TEST_HOUSE))
	$(subst /,\,$(TEST_STACK))
	$(subst /,\,$(TEST_CLI))
	$(subst /,\,$(TEST_GENERATION))

clean:
	if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"