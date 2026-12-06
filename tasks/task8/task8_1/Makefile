CC = gcc
INC_DIR = include
CFLAGS = -Wall -I$(INC_DIR)
LDFLAGS = -lm

SRC_DIR = src
BUILD_DIR = build
TARGET = life

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): main.c $(OBJS)
	$(CC) $(CFLAGS) main.c $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(BUILD_DIR)/game.o
	$(CC) $(CFLAGS) tests/test.c $(BUILD_DIR)/game.o -o tests/test_bin $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) tests/test_bin results/iter_*.txt

.PHONY: all clean test
