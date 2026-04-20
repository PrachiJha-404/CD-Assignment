# PE4: Expression Evaluator
CC = gcc
all: eval

eval_parser.tab.c eval_parser.tab.h: eval_parser.y
	bison -d eval_parser.y

eval_lexer.c: eval_lexer.l eval_parser.tab.h
	flex -o eval_lexer.c eval_lexer.l

eval: eval_parser.tab.c eval_lexer.c
	$(CC) -o eval eval_parser.tab.c eval_lexer.c -lfl -lm

test: eval
	./eval test_eval.txt

clean:
	rm -f eval_parser.tab.c eval_parser.tab.h eval_lexer.c eval eval_parser.output
