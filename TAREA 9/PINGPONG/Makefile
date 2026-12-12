# Makefile del juego Ping Pong en terminal.
# Compila todos los módulos de src/ con gcc y enlaza ncurses.

CC      = gcc
CFLAGS  = -Wall -Wextra -O2
LDFLAGS = -lncurses

SRC_DIR = src
OBJ_DIR = build
TARGET  = pingpong

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean
