BIN       := build/maze
SRC_DIR   := src
INC_DIR   := include
BUILD_DIR := build

SEED    ?=
GENERATOR_ARGS = --generate $(if $(strip $(SEED)),"$(SEED)")
DRAWAPP ?= drawapp-5.0.jar

CC       := gcc
CPPFLAGS := -I$(INC_DIR) -MMD -MP
CFLAGS   := -std=c11 -Wall -Wextra -O2
LDLIBS   :=

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean

all: $(BIN)

$(BUILD_DIR):
	mkdir -p $@

$(BIN): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

draw: $(BIN)
	./$(BIN) $(GENERATOR_ARGS) | java -jar "$(DRAWAPP)"

debug : CFLAGS += -g
debug: $(BIN)
	./$(BIN) $(GENERATOR_ARGS)
	gdb -q --args ./$(BIN) $(GENERATOR_ARGS)

run: $(BIN)
	./$(BIN) $(GENERATOR_ARGS)

clean:
	rm -f $(OBJS) $(DEPS) $(BIN)

-include $(DEPS)
