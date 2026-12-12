# Makefile del juego de ajedrez en C con ncursesw

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
LDLIBS  = -lncursesw
TARGET  = ajedrez
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
