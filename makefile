CC = gcc
CFLAGS = -m32 -g -Wall

.PHONY: all clean part0

all: part0

part0: hexeditplus.c
	$(CC) $(CFLAGS) hexeditplus.c -o part0

clean:
	rm -f hexeditplus