CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGET  = mysh
SRC     = src/main.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

todo1: src/todo1.c
	$(CC) $(CFLAGS) -o todo1 src/todo1.c

clean:
	rm -f $(TARGET) todo1

.PHONY: clean
