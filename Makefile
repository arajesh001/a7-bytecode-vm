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

WARN   := -Wall -Wextra -Wpedantic -Wshadow -Wimplicit-fallthrough
CFLAGS := -std=c11 $(WARN) -Isrc -MMD -MP

ifeq ($(MODE),debug)
  CFLAGS  += -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer
  LDFLAGS += -fsanitize=address,undefined
else ifeq ($(MODE),release)
  CFLAGS  += -O2 -DNDEBUG
else ifeq ($(MODE),valgrind)
  CFLAGS  += -O0 -g
endif

.PHONY: all release valgrind test test-valgrind clean docker-image docker

# ---------- build ----------
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

release:
	$(MAKE) MODE=release

# run one program under valgrind; ARGS are passed straight to a7
# usage (inside Docker): make valgrind ARGS="--ast tests/lexer/empty.a7"
valgrind:
	@if [ -z "$(ARGS)" ]; then \
		echo 'usage: make valgrind ARGS="--tokens|--ast file.a7"' >&2; exit 2; \
	fi
	$(MAKE) MODE=valgrind
	valgrind --leak-check=full --error-exitcode=1 build/$(OS)-valgrind/a7 $(ARGS)

clean:
	rm -rf build

# ---------- docker ----------
docker-image:
	docker build -t a7-dev .

docker:
	docker run --rm -it --cap-add=SYS_PTRACE --security-opt seccomp=unconfined \
		-v "$(CURDIR)":/a7 -w /a7 a7-dev bash

-include $(DEPS)

# ---- tests ----
# golden tests on the debug (ASan + UBSan) build
test: $(TARGET)
	./tests/run.sh $(TARGET)

# golden tests with every run under valgrind (inside Docker); catches leaks
# that ASan on macOS (MY COMPUTER) can't
test-valgrind:
	$(MAKE) MODE=valgrind
	RUNNER="valgrind -q --leak-check=full --error-exitcode=1" ./tests/run.sh build/$(OS)-valgrind/a7
