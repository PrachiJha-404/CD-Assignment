# PE3: Symbol Table
CC = gcc
all: symtab

symtab_parser.tab.c symtab_parser.tab.h: symtab_parser.y
	bison -d symtab_parser.y

symtab_lexer.c: symtab_lexer.l symtab_parser.tab.h
	flex -o symtab_lexer.c symtab_lexer.l

symtab: symtab_parser.tab.c symtab_lexer.c symtab.c
	$(CC) -o symtab symtab_parser.tab.c symtab_lexer.c symtab.c

test: symtab
	./symtab test_symtab.c

clean:
	rm -f symtab_parser.tab.c symtab_parser.tab.h symtab_lexer.c symtab symtab_parser.output
