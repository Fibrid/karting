CC=gcc
CFLAGS=-Wall -Wextra -std=c11

all: karting

karting: main.o karting.o
	$(CC) $(CFLAGS) main.o karting.o -o karting

main.o: main.c karting.h
	$(CC) $(CFLAGS) -c main.c

karting.o: karting.c karting.h
	$(CC) $(CFLAGS) -c karting.c

clean:
	rm -f *.o karting

