# ****************************************************************** MingCLI ***********************************************************
# # ==================================
# # Cleaner - Windows (MinGW) - Staff-Grade
# # ==================================

# # Compiler
# CC = gcc

# # Compiler flags
# CFLAGS = -Wall -Wextra -O2 -DUNICODE -D_UNICODE -Iinclude

# # Linker flags
# LDFLAGS = -mconsole -municode

# # Source files
# SRC = src/logger.c \
#       src/main.c \
#       src/metrics.c \
#       src/organizer.c \
#       src/processor.c \
#       src/renamer.c \
#       src/scanner.c \
#       src/threadpool.c

# # Object files
# OBJ = $(SRC:.c=.o)

# # Output executable
# OUT = build/cleaner.exe

# # ==========================
# # Default target
# # ==========================
# all: $(OUT)

# # ==========================
# # Link executable
# # ==========================
# $(OUT): $(OBJ) | build
# 	$(CC) $(OBJ) -o $(OUT) $(LDFLAGS)

# # ==========================
# # Compile objects
# # ==========================
# %.o: %.c
# 	$(CC) $(CFLAGS) -c $< -o $@

# # ==========================
# # Create build folder
# # ==========================
# build:
# 	mkdir -p build

# # ==========================
# # Clean objects and executable
# # ==========================
# clean:
# 	rm -f $(OBJ)
# 	rm -f $(OUT)

# # ==========================
# # Run Cleaner safely
# # ==========================
# # Usage:
# #   make run TARGET="D:/Testing" FLAGS="--recursive --dry-run"
# run: $(OUT)
# ifndef TARGET
# 	$(error "Please provide TARGET variable, e.g., TARGET=\"D:/Testing\"")
# endif
# 	@echo "[INFO] Running Cleaner on target: $(TARGET)"
# 	@echo "[INFO] Flags: $(FLAGS)"
# 	# Pass TARGET and FLAGS to the executable safely
# 	./$(OUT) "$(TARGET)" $(FLAGS)

# ****************************************************************** CMD ***********************************************************
# ==================================
# Cleaner - Windows CMD (MinGW)
# Professional Production Makefile
# ==================================

# # Compiler
# CC = gcc

# # Build mode (default = release)
# MODE ?= release

# # Directories (use forward slashes!)
# SRC_DIR = src
# INC_DIR = include
# BUILD_DIR = build
# OBJ_DIR = $(BUILD_DIR)/$(MODE)

# # Output executable
# TARGET = $(BUILD_DIR)/cleaner.exe

# # ==================================
# # Compiler Flags
# # ==================================

# CFLAGS_COMMON = -Wall -Wextra -DUNICODE -D_UNICODE -I"$(INC_DIR)"

# ifeq ($(MODE),debug)
#     CFLAGS = $(CFLAGS_COMMON) -g -O0 -DDEBUG
# else
#     CFLAGS = $(CFLAGS_COMMON) -O2
# endif

# LDFLAGS = -mconsole -municode

# # ==================================
# # Source Files
# # ==================================

# SRC = \
#     $(SRC_DIR)/logger.c \
#     $(SRC_DIR)/main.c \
#     $(SRC_DIR)/metrics.c \
#     $(SRC_DIR)/organizer.c \
#     $(SRC_DIR)/processor.c \
#     $(SRC_DIR)/renamer.c \
#     $(SRC_DIR)/scanner.c \
#     $(SRC_DIR)/threadpool.c

# # Convert src/*.c -> build/mode/*.o
# OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# # ==================================
# # Default Target
# # ==================================

# all: info directories $(TARGET)

# # ==================================
# # Build Info
# # ==================================

# info:
# 	@echo.
# 	@echo ===============================
# 	@echo   Building Cleaner ($(MODE))
# 	@echo ===============================
# 	@echo.

# # ==================================
# # Create Directories (CMD-safe)
# # ==================================

# directories:
# 	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
# 	@if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"

# # ==================================
# # Linking
# # ==================================

# $(TARGET): $(OBJ)
# 	@echo [LD] Linking executable...
# 	@$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)
# 	@echo [SUCCESS] Build completed.

# # ==================================
# # Compilation
# # ==================================

# $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
# 	@echo [CC] $<
# 	@$(CC) $(CFLAGS) -c $< -o $@

# # ==================================
# # Clean (CMD Compatible)
# # ==================================

# clean:
# 	@echo Cleaning build files...
# 	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
# 	@echo Clean complete.

# # ==================================
# # Run Target
# # Usage:
# # mingw32-make run TARGET="D:/Testing" FLAGS="--recursive"
# # ==================================

# run: all
# ifndef TARGET
# 	$(error Please provide TARGET="D:/Path")
# endif
# 	@echo Running Cleaner...
# 	@$(TARGET) "$(TARGET)" $(FLAGS)

# ============================================================
# Cleaner - Enterprise Build System (Windows + MinGW)
# Automatic source discovery + dependency tracking
# ============================================================

# # ------------------------------
# # Compiler
# # ------------------------------
# CC := gcc

# # ------------------------------
# # Build Mode (release default)
# # ------------------------------
# MODE ?= release

# # ------------------------------
# # Directories
# # ------------------------------
# SRC_DIR := src
# INC_DIR := include
# BUILD_DIR := build
# OBJ_DIR := $(BUILD_DIR)/$(MODE)
# DEP_DIR := $(OBJ_DIR)/deps

# TARGET := $(BUILD_DIR)/cleaner.exe

# # ------------------------------
# # Flags
# # ------------------------------

# CFLAGS_COMMON := -Wall -Wextra -DUNICODE -D_UNICODE -I"$(INC_DIR)" -MMD -MP

# ifeq ($(MODE),debug)
#     CFLAGS := $(CFLAGS_COMMON) -g -O0 -DDEBUG
# else
#     CFLAGS := $(CFLAGS_COMMON) -O2
# endif

# LDFLAGS := -mconsole -municode

# # ------------------------------
# # Automatic Source Discovery
# # ------------------------------

# SRC := $(wildcard $(SRC_DIR)/*.c)

# # Convert:
# # src/file.c → build/mode/file.o
# OBJ := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))

# # Dependency files (.d)
# DEP := $(patsubst %.o,%.d,$(OBJ))

# # ------------------------------
# # Default Target
# # ------------------------------

# .PHONY: all clean run info directories

# all: info directories $(TARGET)

# # ------------------------------
# # Build Info
# # ------------------------------

# info:
# 	@echo.
# 	@echo =====================================
# 	@echo    Cleaner Build System ($(MODE))
# 	@echo =====================================
# 	@echo.

# # ------------------------------
# # Directory Creation
# # ------------------------------

# directories:
# 	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
# 	@if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"
# 	@if not exist "$(DEP_DIR)" mkdir "$(DEP_DIR)"

# # ------------------------------
# # Linking
# # ------------------------------

# $(TARGET): $(OBJ)
# 	@echo [LD] Linking executable...
# 	@$(CC) $(OBJ) -o $@ $(LDFLAGS)
# 	@echo [SUCCESS] Build completed.

# # ------------------------------
# # Compilation Rule
# # ------------------------------

# $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
# 	@echo [CC] $<
# 	@$(CC) $(CFLAGS) -c $< -o $@

# # ------------------------------
# # Include Auto Dependencies
# # ------------------------------

# -include $(DEP)

# # ------------------------------
# # Clean
# # ------------------------------

# clean:
# 	@echo Cleaning build artifacts...
# 	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
# 	@echo Clean complete.

# # ------------------------------
# # Run
# # Usage:
# # mingw32-make run TARGET="D:/Test" FLAGS="--recursive"
# # ------------------------------

# run: all
# ifndef TARGET
# 	$(error Please provide TARGET="D:/Path")
# endif
# 	@echo Running Cleaner...
# 	@$(TARGET) "$(TARGET)" $(FLAGS)

# ============================================================
# Cleaner - Enterprise Cross-Platform Build System
# Windows (MinGW) + Linux
# Modes: release, debug, asan, pgo-generate, pgo-use
# ============================================================

# # ------------------------------------------------------------
# # Detect OS
# # ------------------------------------------------------------
# ifeq ($(OS),Windows_NT)
#     EXE_EXT := .exe
#     RM_CMD := rmdir /S /Q
#     MKDIR_CMD := if not exist
#     LDFLAGS += -mconsole -municode
# else
#     EXE_EXT :=
#     RM_CMD := rm -rf
#     MKDIR_CMD := mkdir -p
# endif

# # ------------------------------------------------------------
# # Project Info
# # ------------------------------------------------------------
# PROJECT := cleaner
# VERSION := 1.0.0
# GIT_HASH := $(shell git rev-parse --short HEAD 2> NUL)

# # ------------------------------------------------------------
# # Compiler
# # ------------------------------------------------------------
# CC := gcc
# MODE ?= release

# # ------------------------------------------------------------
# # Directories
# # ------------------------------------------------------------
# SRC_DIR := src
# INC_DIR := include
# BUILD_DIR := build
# OBJ_DIR := $(BUILD_DIR)/$(MODE)
# TARGET := $(BUILD_DIR)/$(PROJECT)$(EXE_EXT)

# # ------------------------------------------------------------
# # Automatic Source Discovery
# # ------------------------------------------------------------
# SRC := $(wildcard $(SRC_DIR)/*.c)
# OBJ := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))
# DEP := $(OBJ:.o=.d)

# # ------------------------------------------------------------
# # Base Flags
# # ------------------------------------------------------------
# CFLAGS_COMMON := -Wall -Wextra -I$(INC_DIR) -MMD -MP \
#                  -DVERSION=\"$(VERSION)\" \
#                  -DGIT_HASH=\"$(GIT_HASH)\"

# # ------------------------------------------------------------
# # Mode Configurations
# # ------------------------------------------------------------

# ifeq ($(MODE),debug)
#     CFLAGS := $(CFLAGS_COMMON) -O0 -g -DDEBUG
# endif

# ifeq ($(MODE),release)
#     CFLAGS := $(CFLAGS_COMMON) -O3 -flto
#     LDFLAGS += -flto
# endif

# ifeq ($(MODE),asan)
#     CFLAGS := $(CFLAGS_COMMON) -O1 -g -fsanitize=address
#     LDFLAGS += -fsanitize=address
# endif

# ifeq ($(MODE),pgo-generate)
#     CFLAGS := $(CFLAGS_COMMON) -O3 -fprofile-generate
#     LDFLAGS += -fprofile-generate
# endif

# ifeq ($(MODE),pgo-use)
#     CFLAGS := $(CFLAGS_COMMON) -O3 -fprofile-use -fprofile-correction -flto
#     LDFLAGS += -fprofile-use -flto
# endif

# # ------------------------------------------------------------
# # Targets
# # ------------------------------------------------------------

# .PHONY: all clean run analyze test info directories

# all: info directories $(TARGET)

# info:
# 	@echo =====================================
# 	@echo  Building $(PROJECT) ($(MODE))
# 	@echo  Version: $(VERSION)
# 	@echo  Git: $(GIT_HASH)
# 	@echo =====================================

# directories:
# ifeq ($(OS),Windows_NT)
# 	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
# 	@if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"
# else
# 	@mkdir -p $(OBJ_DIR)
# endif

# $(TARGET): $(OBJ)
# 	@echo [LD] Linking...
# 	@$(CC) $(OBJ) -o $@ $(LDFLAGS)
# 	@echo [SUCCESS] Build complete.

# $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
# 	@echo [CC] $<
# 	@$(CC) $(CFLAGS) -c $< -o $@

# -include $(DEP)

# # ------------------------------------------------------------
# # Static Analysis
# # ------------------------------------------------------------
# analyze:
# 	@echo Running static analysis...
# 	@cppcheck --enable=all --inconclusive --std=c11 $(SRC_DIR)

# # ------------------------------------------------------------
# # Unit Tests (expects tests/Makefile)
# # ------------------------------------------------------------
# test:
# 	@echo Running unit tests...
# 	@$(MAKE) -C tests

# # ------------------------------------------------------------
# # Run
# # ------------------------------------------------------------
# run: all
# 	@$(TARGET)

# # ------------------------------------------------------------
# # Clean
# # ------------------------------------------------------------
# clean:
# ifeq ($(OS),Windows_NT)
# 	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
# else
# 	@rm -rf $(BUILD_DIR)
# endif

# ============================================================
# Cleaner - Enterprise Cross-Platform Build System
# Supports: Windows (MinGW) + Linux
# Modes: release, debug, asan, pgo-generate, pgo-use
# ============================================================

# ------------------------------------------------------------
# Detect OS
# ------------------------------------------------------------
ifeq ($(OS),Windows_NT)
    EXE_EXT := .exe
    RM_CMD := rmdir /S /Q
    MKDIR_CMD := if not exist
    LDFLAGS += -mconsole -municode
else
    EXE_EXT :=
    RM_CMD := rm -rf
    MKDIR_CMD := mkdir -p
endif

# ------------------------------------------------------------
# Project Info
# ------------------------------------------------------------
PROJECT := cleaner
VERSION := 1.0.0
GIT_HASH := $(shell git rev-parse --short HEAD 2> NUL)

# ------------------------------------------------------------
# Compiler
# ------------------------------------------------------------
CC := gcc
MODE ?= release

# ------------------------------------------------------------
# Directories
# ------------------------------------------------------------
SRC_DIR := src
INC_DIR := include
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/$(MODE)
TARGET := $(BUILD_DIR)/$(PROJECT)$(EXE_EXT)

# ------------------------------------------------------------
# Automatic Source Discovery
# ------------------------------------------------------------
SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

# ------------------------------------------------------------
# Base Flags
# ------------------------------------------------------------
CFLAGS_COMMON := -Wall -Wextra -I$(INC_DIR) -MMD -MP \
                 -DVERSION=\"$(VERSION)\" \
                 -DGIT_HASH=\"$(GIT_HASH)\"

LDFLAGS := $(LDFLAGS)

# ------------------------------------------------------------
# Mode Configurations
# ------------------------------------------------------------

ifeq ($(MODE),debug)
    CFLAGS := $(CFLAGS_COMMON) -O0 -g -DDEBUG
endif

ifeq ($(MODE),release)
    CFLAGS := $(CFLAGS_COMMON) -O3 -flto
    LDFLAGS += -flto
endif

ifeq ($(MODE),asan)
    CFLAGS := $(CFLAGS_COMMON) -O1 -g -fsanitize=address
    LDFLAGS += -fsanitize=address
endif

ifeq ($(MODE),pgo-generate)
    CFLAGS := $(CFLAGS_COMMON) -O3 -fprofile-generate
    LDFLAGS += -fprofile-generate
endif

ifeq ($(MODE),pgo-use)
    CFLAGS := $(CFLAGS_COMMON) -O3 -fprofile-use -fprofile-correction -flto
    LDFLAGS += -fprofile-use -flto
endif

# ------------------------------------------------------------
# Targets
# ------------------------------------------------------------

.PHONY: all clean run analyze test info directories

all: info directories $(TARGET)

info:
	@echo =====================================
	@echo  Building $(PROJECT) ($(MODE))
	@echo  Version: $(VERSION)
	@echo  Git: $(GIT_HASH)
	@echo =====================================

directories:
ifeq ($(OS),Windows_NT)
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	@if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"
else
	@mkdir -p $(OBJ_DIR)
endif

$(TARGET): $(OBJ)
	@echo [LD] Linking...
	@$(CC) $(OBJ) -o $@ $(LDFLAGS)
	@echo [SUCCESS] Build complete.

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@echo [CC] $<
	@$(CC) $(CFLAGS) -c $< -o $@

-include $(DEP)

# ------------------------------------------------------------
# Static Analysis
# ------------------------------------------------------------
analyze:
	@echo Running static analysis...
	@cppcheck --enable=all --inconclusive --std=c11 $(SRC_DIR)

# ------------------------------------------------------------
# Unit Tests (optional tests/ directory)
# ------------------------------------------------------------
test:
	@echo Running unit tests...
	@$(MAKE) -C tests

# ------------------------------------------------------------
# Run
# ------------------------------------------------------------
run: all
	@$(TARGET)

# ------------------------------------------------------------
# Clean
# ------------------------------------------------------------
clean:
ifeq ($(OS),Windows_NT)
	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
else
	@rm -rf $(BUILD_DIR)
endif


# # # make run TARGET=D:/Testing

# # # # Build the project
# # # make

# # # # Clean build artifacts
# # # make clean


