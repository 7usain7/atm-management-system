CC = cc
CFLAGS = -Wall -Wextra
SRC_DIR = src

SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/system.c $(SRC_DIR)/auth.c
OBJS = $(SRC_DIR)/main.o $(SRC_DIR)/system.o $(SRC_DIR)/auth.o
TARGET = atm

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/header.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
