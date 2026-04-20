# PE1: C Lexer
CC = gcc
all: clexer

clexer.c: clexer.l
	flex -o clexer.c clexer.l

clexer: clexer.c
	$(CC) -o clexer clexer.c

test: clexer
	./clexer test_input.c

clean:
	rm -f clexer.c clexer
