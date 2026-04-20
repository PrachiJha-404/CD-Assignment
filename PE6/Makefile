CC      = gcc
CFLAGS  = -Wall -g

all: pe6

pe6: pe6.tab.c pe6.lex.c
	$(CC) $(CFLAGS) -o pe6 pe6.tab.c pe6.lex.c -lfl

pe6.tab.c pe6.tab.h: pe6.y
	bison -d pe6.y -o pe6.tab.c

pe6.lex.c: pe6.l pe6.tab.h
	flex -o pe6.lex.c pe6.l

clean:
	rm -f pe6 pe6.tab.c pe6.tab.h pe6.lex.c

test: pe6
	echo "x = a + b * c - d;" | ./pe6
	echo "---"
	echo "result = (x + 2) * (y - z);" | ./pe6

.PHONY: all clean test