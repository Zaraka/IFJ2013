CC=gcc
CFLAGS=-std=c99 -Wall -pedantic -g
BIN=ifj

.PHONY: clean

all: main.o controller.o parser.o sstring.o scanner.o ial.o
	$(CC) $(CFLAGS) main.o controller.o parser.o ial.o sstring.o scanner.o -o $(BIN)
	$(clean)
main.o:
	$(CC) $(CFLAGS) -c main.c
controller.o:
	$(CC) $(CFLAGS) -c controller.c
scanner.o:
	$(CC) $(CFLAGS) -c scanner.c
parser.o:
	$(CC) $(CFLAGS) -c parser.c
#inter.o:
#	$(CC) $(CFLAGS) -c inter.c
ial.o:
	$(CC) $(CFLAGS) -c ial.c
sstring.o:
	$(CC) $(CFLAGS) -c sstring.c
#term.o:
#	$(CC) $(CFLAGS) -c term.c
clean:
	rm -f *.o $(BIN)