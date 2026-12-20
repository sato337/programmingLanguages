CC = gcc
INC_DIR = include
CFLAGS = -Wall -I$(INC_DIR)

SRC_DIR = src
BUILD_DIR = build
TARGET = crypt_rsa

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): main.c $(OBJS)
	$(CC) $(CFLAGS) main.c $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(BUILD_DIR)/xorFile.o
	$(CC) $(CFLAGS) tests/test.c $(BUILD_DIR)/xorFile.o -o tests/test_bin $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) tests/test_bin *.enc key

.PHONY: all clean test
