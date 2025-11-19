CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Iinclude

SRC = src/main.c src/cli.c src/todo.c src/storage.c
OBJ = $(SRC:.c=.o)
TARGET = todo_cli

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
