CC     = gcc
CFLAGS = -Wall -Wextra -g -std=c11 -Iinclude -MMD -MP
BUILD  = build
SRC    = src
TEST   = test

APP  = app
TEST_APP = test_app

OBJS = $(BUILD)/main.o \
       $(BUILD)/palindrome.o \
       $(BUILD)/trigram.o

TEST_OBJS = $(BUILD)/test_main.o \
            $(BUILD)/palindrome.o \
            $(BUILD)/trigram.o

DEPS = $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all clean test

all: $(APP)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/main.o: main.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: $(SRC)/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/test_main.o: $(TEST)/test_main.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(APP): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_APP): $(TEST_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

test: $(TEST_APP)
	./$(TEST_APP)

clean:
	rm -rf $(BUILD) $(APP) $(TEST_APP)

-include $(DEPS)

