CC       = gcc
CFLAGS   = -Wall -Wextra -Iinclude
TARGET   = palindrome
BUILD    = build

VPATH    = src

SRCS     = main.c src/task.c src/palindrome.c
OBJS     = $(addprefix $(BUILD)/,$(notdir $(SRCS:.c=.o)))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD)/%.o: %.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c -o $@ $<

run: $(TARGET)
	./$(TARGET) test/sample.txt

clean:
	rm -rf $(BUILD) $(TARGET)

.PHONY: all run clean
