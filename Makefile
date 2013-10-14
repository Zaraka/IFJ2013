CC=gcc
CFLAGS=-std=c99 -Wall -pedantic -g
BIN=ifj

all: controller.o scanner.o parser.o sstring.o ial.o
	$(CC) $(CFLAGS) controller.o scanner.o parser.o ial.o sstring.o -o $(BIN)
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
	rm -rf *o $(BIN)