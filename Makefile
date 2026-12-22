CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = apc
SOURCES = main.c apc.c add.c sub.c mul.c div.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) apc.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o
