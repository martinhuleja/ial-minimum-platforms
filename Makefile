# File:    Makefile
# Author:  Martin Huleja (xhulejm00), FIT VUT
# Project: IAL - Minimum Platforms Problem

.PHONY: help all debug test graphs clean format-check format docs clean-docs distclean zip clean-all

.DEFAULT_GOAL := all

# ===================================================================
# ============================== HELP ===============================
# ===================================================================

help:
	@printf '%s\n' \
	  'Usage: make [target] [VARIABLE=value ...]' \
	  '' \
	  'Targets:' \
	  '  help          Show this help message' \
	  '  all           Build the C executable (default)' \
		'  test          Run tests' \
		'  graph				 Measure CPU time of algorithms' \
	  '  clean         Remove the executables' \
	  '  format-check  Check C source and header formatting' \
	  '  format        Format C sources and headers in place' \
	  '  docs          Build the LaTeX documentation as PDF' \
	  '  clean-docs    Remove LaTeX auxiliary files' \
		'  distclean     Remove PDF documentation' \
	  '  zip           Clean generated files and create a ZIP archive' \
	  '  clean-all     Remove the executable, LaTeX auxiliary files, PDF and ZIP' \

# ===================================================================
# ========================== C COMPILATION ==========================
# ===================================================================

CC = gcc
BASE_CFLAGS = -std=c11 -Wall -Wextra -pedantic
CFLAGS = $(BASE_CFLAGS) -O2
DEBUG_FLAGS = $(BASE_CFLAGS) -Werror -g -O0
SRC_PATH = src
SRC_FILES = $(wildcard $(SRC_PATH)/*.c)
HEADER_FILES = $(wildcard $(SRC_PATH)/*.h)
TARGET = minimum-platforms
TARGET_FLAGS ?=

# Compiles the target binary
all: $(TARGET)

$(TARGET): $(SRC_FILES) $(HEADER_FILES) Makefile
	$(CC) $(CFLAGS) $(SRC_FILES) -o $@

debug: $(SRC_FILES) $(HEADER_FILES) Makefile
	$(CC) $(DEBUG_FLAGS) $(SRC_FILES) -o $(TARGET)

# ----- TESTS -----
TEST_PATH = tests
MODULE_FILES = $(filter-out $(SRC_PATH)/main.c, $(SRC_FILES))
TEST_TARGET = run-tests
TEST_FLAGS ?=

test: $(MODULE_FILES) tests/correctness-tests.c $(HEADER_FILES) Makefile
	$(CC) $(BASE_CFLAGS) -I$(SRC_PATH) $(MODULE_FILES) tests/correctness-tests.c -o $(TEST_TARGET)
	./$(TEST_TARGET) $(TEST_FLAGS)

TEST_CASES_TARGET = test-cases
OUTPUT_FOLDER = output

test-cases: $(MODULE_FILES) tests/generate-test-cases.c $(HEADER_FILES) Makefile
	$(CC) $(BASE_CFLAGS) -I$(SRC_PATH) $(MODULE_FILES) tests/generate-test-cases.c -o $(TEST_CASES_TARGET)
	mkdir -p $(OUTPUT_FOLDER)
	./$(TEST_CASES_TARGET)

graphs:
	make all
	python3 -c "import os; os.makedirs('$(OUTPUT_FOLDER)', exist_ok=True)"
	python3 -c "import os, subprocess; subprocess.run([os.path.join('.', '$(TARGET)'), *'$(TARGET_FLAGS)'.split()], check=True)"
	python3 -c "import os, subprocess; subprocess.run([os.path.join('.', '$(TARGET)'), *'$(TARGET_FLAGS)'.split(), '--sorted'], check=True)"
	python3 src/plot-graphs.py

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(TEST_CASES_TARGET)

# ===================================================================
# ========================== CLANG FORMAT ===========================
# ===================================================================

FORMAT = clang-format
FORMAT_CHECK_FLAGS = --dry-run -Werror
SRC_FORMAT_FILES = $(wildcard $(SRC_PATH)/*.c $(SRC_PATH)/*.h $(TEST_PATH)/*.c)

# Checks formatting of source files
format-check:
	$(FORMAT) $(FORMAT_CHECK_FLAGS) $(SRC_FORMAT_FILES)

# Formats source files
format:
	$(FORMAT) -i $(SRC_FORMAT_FILES)

# ===================================================================
# ======================== LATEX COMPILATION ========================
# ===================================================================

TEX_NAME = technicka-zprava
TEX_FILE = $(TEX_NAME).tex
TEX_PATH = docs
TEX_TARGET = $(TEX_NAME).pdf

docs: $(TEX_PATH)/$(TEX_TARGET)

$(TEX_PATH)/$(TEX_TARGET): $(TEX_PATH)/$(TEX_FILE) Makefile
	cd docs && pdflatex -interaction=nonstopmode -halt-on-error $(TEX_FILE)
	cd docs && pdflatex -interaction=nonstopmode -halt-on-error $(TEX_FILE)

clean-docs:
	rm -f $(TEX_PATH)/$(TEX_NAME).aux
	rm -f $(TEX_PATH)/$(TEX_NAME).log
	rm -f $(TEX_PATH)/$(TEX_NAME).out
	rm -f $(TEX_PATH)/$(TEX_NAME).ps

distclean:
	rm -f $(TEX_PATH)/$(TEX_TARGET)

# ===================================================================
# ======================== COMPRESS INTO ZIP ========================
# ===================================================================

ZIP_SRC_FILES = $(SRC_FILES) $(HEADER_FILES) Makefile $(TEX_TARGET) README.md
ZIP_TARGET = xhulejm00.zip

zip:
	make clean-all
	make docs && make clean-docs
	mv $(TEX_PATH)/$(TEX_TARGET) .
	zip -r $(ZIP_TARGET) $(ZIP_SRC_FILES)
	rm -f $(TEX_TARGET)

# ===================================================================
# ============================ CLEAN ALL ============================
# ===================================================================

clean-all: clean clean-docs distclean
	rm -rf $(ZIP_TARGET) $(OUTPUT_FOLDER)
