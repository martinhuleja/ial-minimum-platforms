# File:    Makefile
# Author:  Martin Huleja (xhulejm00), FIT VUT
# Project: IAL - Minimum Platforms Problem

.PHONY: help all debug clean format-check format docs clean-docs distclean zip clean-all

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
	  '  clean         Remove the C executable' \
	  '  format-check  Check C source and header formatting' \
	  '  format        Format C sources and headers in place' \
	  '  docs          Build the LaTeX documentation as PDF' \
	  '  clean-docs    Remove LaTeX auxiliary files' \
		'  distclean     Remove PDF documentation' \
	  '  zip           Clean generated files and create a ZIP archive' \
	  '  clean-all     Remove the executable, LaTeX auxiliary files, PDF and ZIP' \
	  '' \
	  'Examples:' \
	  '  make' \
	  '  make all CC=clang TARGET=my-program' \
	  '  make format-check' \
	  '  make zip ZIP_TARGET=project.zip'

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
TARGET = target

# Compiles the target binary
all: $(TARGET)

$(TARGET): $(SRC_FILES) $(HEADER_FILES) Makefile
	$(CC) $(CFLAGS) $(SRC_FILES) -o $@

debug: $(SRC_FILES) $(HEADER_FILES) Makefile
	$(CC) $(DEBUG_FLAGS) $(SRC_FILES) -o $(TARGET)

clean:
	rm -f $(TARGET)

# ===================================================================
# ========================== CLANG FORMAT ===========================
# ===================================================================

FORMAT = clang-format
FORMAT_CHECK_FLAGS = --dry-run -Werror
SRC_FORMAT_FILES = $(wildcard $(SRC_PATH)/*.c $(SRC_PATH)/*.h)

# Checks formatting of source files
format-check:
	$(FORMAT) $(FORMAT_CHECK_FLAGS) $(SRC_FORMAT_FILES)

# Formats source files
format:
	$(FORMAT) -i $(SRC_FORMAT_FILES)

# ===================================================================
# ======================== LATEX COMPILATION ========================
# ===================================================================

TEX_NAME = docs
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
	rm -f $(ZIP_TARGET)
