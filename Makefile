LIBNAME := csparse

# Compiler definitions
CC := gcc
CFLAGS := -O3 -Wall -Wextra
AR := ar
ARFLAGS := -rcs

# External libraries used
EXT_LIBS := m

# File extensions
SRC_EXT := .c
INC_EXT := .h
LIB_EXT := .a
OBJ_EXT := .o

# Directories
SRC_DIR := src
INC_DIR := inc
LIB_DIR := lib
OBJ_DIR := obj
BIN_DIR := bin

# File globs
SRCS := $(filter-out $(SRC_DIR)/main.c,$(wildcard $(SRC_DIR)/*$(SRC_EXT)))
INCS := $(wildcard $(INC_DIR)/*$(INC_EXT))
OBJS := $(SRCS:$(SRC_DIR)/%$(SRC_EXT)=$(OBJ_DIR)/%$(OBJ_EXT))

# Library target
LIB := $(LIB_DIR)/lib$(LIBNAME)$(LIB_EXT)

# Executable target
EXE := $(BIN_DIR)/main

# Default target
build: build-lib build-exe
.PHONY: build

# Build all and make compile_commands
all: compile_commands.json
.PHONY: all

# Executable target
build-exe: $(EXE)
.PHONY: build-exe

# Library target
build-lib: $(LIB)
.PHONY: build-lib

# Run executable target
run: $(EXE)
	./$(EXE)
.PHONY: run

# Clean target
clean:
	rm -f $(wildcard $(OBJ_DIR)/*$(OBJ_EXT))
	rm -f $(wildcard $(LIB_DIR)/*$(LIB_EXT))
	rm -f $(EXE)
	rm -f compile_commands.json
.PHONY: clean

re: clean all
.PHONY: re

rerun: clean run
.PHONY: rerun

valgrind: $(EXE)
	valgrind --leak-check=full --show-leak-kinds=all ./$(EXE)

# Format sources
format:
	@for source in $(SRCS) $(INCS); \
	do \
		clang-format -i $$source; \
	done
.PHONY: format

compile_commands.json compile_commands:
	@make clean
	bear -- make

# Build executable linking library
$(EXE): $(SRC_DIR)/main.c $(LIB) $(INCS)
	$(CC) $(CFLAGS) $< -o $@ -I$(INC_DIR) -L$(LIB_DIR) -l$(LIBNAME) $(addprefix -l,$(EXT_LIBS))

# Build library from object files
$(LIB): $(OBJS)
	$(AR) $(ARFLAGS) $@ $(OBJS)

# Compile sources into object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INCS)
	$(CC) $(CFLAGS) -static -c $< -o $@ -I$(INC_DIR) $(addprefix -l,$(EXT_LIBS))
