CC = gcc
INC_DIR = include
CFLAGS = -Wall  -I$(INC_DIR)
LDFLAGS = -lm

SRC_DIR = src
BUILD_DIR = build
TARGET = calc_euler

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

all: $(TARGET)

$(TARGET): main.c $(OBJS)
	$(CC) $(CFLAGS) main.c $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(BUILD_DIR)/euler_calculator.o
	$(CC) $(CFLAGS) tests/test.c $(BUILD_DIR)/euler_calculator.o -o tests/test_bin $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) tests/test_bin

.PHONY: all clean test
