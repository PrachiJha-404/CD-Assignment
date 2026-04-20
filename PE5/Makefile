# PE5: AST + Postorder Traversal
CC = gcc
all: ast

ast_parser.tab.c ast_parser.tab.h: ast_parser.y
	bison -d ast_parser.y

ast_lexer.c: ast_lexer.l ast_parser.tab.h
	flex -o ast_lexer.c ast_lexer.l

ast: ast_parser.tab.c ast_lexer.c
	$(CC) -o ast ast_parser.tab.c ast_lexer.c -lfl

test: ast
	./ast test_ast.txt

clean:
	rm -f ast_parser.tab.c ast_parser.tab.h ast_lexer.c ast ast_parser.output
