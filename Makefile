CC=gcc
CFLAGS=-std=c99 -Wall -pedantic -g
BIN=ifj

all: controller.o scanner.o parser.o inter.o sstring.o ial.o 
	$(CC) $(CFLAGS) controller.o scanner.o parser.o inter.o ial.o error_codes.o sstring.o term.o -o $(BIN)
test-ial: sstring.o ial.o ial-test.o
	$(CC) $(CFLAGS) ial.o sstring.o ial-test.o -o $(BIN)
controller.o:
	$(CC) $(CFLAGS) -c controller.c
scanner.o:
	$(CC) $(CFLAGS) -c scanner.c
parser.o:
	$(CC) $(CFLAGS) -c parser.c
inter.o:
	$(CC) $(CFLAGS) -c inter.c
ial.o:
	$(CC) $(CFLAGS) -c ial.c
error_codes.o:
	$(CC) $(CFLAGS) -c error_codes.c
sstring.o:
	$(CC) $(CFLAGS) -c sstring.c
term.o:
	$(CC) $(CFLAGS) -c term.c
ial-test:
	$(CC) $(CFLAGS) -c ial-test.c

clean:
	rm -rf *o $(BIN)