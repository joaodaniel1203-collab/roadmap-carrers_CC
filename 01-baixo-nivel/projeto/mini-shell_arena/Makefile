CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -Iinclude -fsanitize=address,undefined
SRCS = src/main.c src/shell.c src/arena.c
TARGET = msh

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
