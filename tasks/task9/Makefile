CC = gcc
INC_DIR = include
CFLAGS = -Wall -Wextra -I$(INC_DIR) -D_POSIX_C_SOURCE=199309L
LDFLAGS = 

SRC_DIR = src
BUILD_DIR = build
TARGET = algo

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): main.c $(OBJS)
	$(CC) $(CFLAGS) main.c $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(BUILD_DIR)/sorting.o $(BUILD_DIR)/searching.o \
      $(BUILD_DIR)/comparator.o
	$(CC) $(CFLAGS) tests/test.c $(BUILD_DIR)/sorting.o \
	$(BUILD_DIR)/searching.o $(BUILD_DIR)/comparator.o \
	-o tests/test_bin $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) tests/test_bin

.PHONY: all clean test

