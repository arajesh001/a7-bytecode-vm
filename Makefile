# ---------- configuration ----------
CC     := clang
OS     := $(shell uname -s | tr A-Z a-z)
MODE   ?= debug
BUILD  := build/$(OS)-$(MODE)
TARGET := $(BUILD)/a7

# every .c file under src/, and the matching .o/.d paths in BUILD
SRCS := $(shell find src -name '*.c')
OBJS := $(SRCS:%.c=$(BUILD)/%.o)
DEPS := $(OBJS:.o=.d)

WARN   := -Wall -Wextra -Wpedantic -Wshadow
CFLAGS := -std=c11 $(WARN) -Isrc -MMD -MP

ifeq ($(MODE),debug)
  CFLAGS  += -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer
  LDFLAGS += -fsanitize=address,undefined
else ifeq ($(MODE),release)
  CFLAGS  += -O2 -DNDEBUG
else ifeq ($(MODE),valgrind)
  CFLAGS  += -O0 -g
endif

.PHONY: all release valgrind clean docker-image docker

# ---------- build ----------
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

release:
	$(MAKE) MODE=release

# usage (inside Docker): make valgrind FILE=tests/lang/hello.a7
valgrind:
	$(MAKE) MODE=valgrind
	valgrind --leak-check=full --error-exitcode=1 build/$(OS)-valgrind/a7 $(FILE)

clean:
	rm -rf build

# ---------- docker ----------
docker-image:
	docker build -t a7-dev .

docker:
	docker run --rm -it -v "$(CURDIR)":/a7 -w /a7 a7-dev bash

-include $(DEPS)

# ---- tests ----
test: $(TARGET)
	./tests/run.sh $(TARGET)
