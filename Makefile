CC=gcc
CFLAGS=-g -Wall -Wextra -Werror
BUILD_DIR=build

run: build
	./$(BUILD_DIR)/main

build: always main.c vector.c
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/main main.c vector.c

always:
	mkdir -p $(BUILD_DIR)
