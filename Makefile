CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGET  = mysh
SRC     = src/main.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: clean
