CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
SRC = src/main.c src/parking.c src/storage.c
TARGET = parking

.PHONY: all dev clean

all: $(TARGET)

$(TARGET): $(SRC) include/parking.h include/storage.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

dev: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) bin/*
