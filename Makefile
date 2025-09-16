# list/Makefile
#
# Makefile for list implementation and test file.
#
# <Author>

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = list
OBJS = list.o main.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

main.o: main.c list.h
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: clean