CC ?= cc

NAME	:= portfile
BUILD	:= build
SRC_DIR	:= src

UNAME_S ?= $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
LIB_EXT		?= dylib
SHARED_LDFLAGS	?= -dynamiclib
else
LIB_EXT		?= so
SHARED_LDFLAGS	?= -shared
endif

LIB	:= libtree-sitter-$(NAME).$(LIB_EXT)
SRC	:= $(SRC_DIR)/parser.c $(SRC_DIR)/scanner.c
TARGET	:= $(BUILD)/$(LIB)

EMACS_TREESIT	:= $(HOME)/.emacs.d/tree-sitter
EMACS_TARGET	:= $(EMACS_TREESIT)/$(LIB)

CPPFLAGS ?=
CFLAGS	 ?=
LDFLAGS	 ?=
LDLIBS	 ?=

.PHONY: all build test clean emacs

all: build

build: $(TARGET)

$(TARGET): $(SRC) $(SRC_DIR)/tree_sitter/parser.h
	@mkdir -p "$(BUILD)"
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -fPIC -I$(SRC_DIR) $(SRC) $(SHARED_LDFLAGS) -o "$@" $(LDLIBS)

test:
	tree-sitter test

emacs: build
	@mkdir -p "$(EMACS_TREESIT)"
	cp "$(TARGET)" "$(EMACS_TARGET)"
	@echo "Installed $(EMACS_TARGET)"

clean:
	rm -rf "$(BUILD)"
