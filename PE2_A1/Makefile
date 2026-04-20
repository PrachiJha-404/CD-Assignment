# PE2 + Assignment 1: Syntax Validator
CC = gcc
all: parser

parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

lexer.c: lexer.l parser.tab.h
	flex -o lexer.c lexer.l

parser: parser.tab.c lexer.c
	$(CC) -o parser parser.tab.c lexer.c

test: parser
	@echo "=== Valid input ===" && ./parser test_valid.c
	@echo "=== Invalid input ===" && echo "int a = ; b = 5;" | ./parser; true

clean:
	rm -f parser.tab.c parser.tab.h lexer.c parser parser.output
