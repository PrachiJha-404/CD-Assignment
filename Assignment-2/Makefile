CC     = gcc
CFLAGS = -Wall -g

all: a2

a2: a2.tab.o a2.lex.o ast.o
	$(CC) $(CFLAGS) -o a2 a2.tab.o a2.lex.o ast.o -lfl

a2.tab.c a2.tab.h: a2.y
	bison -d a2.y -o a2.tab.c

a2.lex.c: a2.l a2.tab.h
	flex -o a2.lex.c a2.l

a2.tab.o: a2.tab.c
	$(CC) $(CFLAGS) -c a2.tab.c

a2.lex.o: a2.lex.c
	$(CC) $(CFLAGS) -c a2.lex.c

ast.o: ast.c ast.h
	$(CC) $(CFLAGS) -c ast.c

clean:
	rm -f a2 *.o a2.tab.c a2.tab.h a2.lex.c

# ── quick smoke tests ──
test-assign: a2
	@echo "--- arithmetic assignment ---"
	printf 'x = a + b * c - d;\n' | ./a2

test-if: a2
	@echo "--- if-else ---"
	printf 'if (a < b) { x = a + 1; } else { x = b + 1; }\n' | ./a2

test-dowhile: a2
	@echo "--- do-while ---"
	printf 'do { x = x + 1; } while (x < n);\n' | ./a2

test-combined: a2
	@echo "--- combined program ---"
	printf 'do { if (i < n) { sum = sum + i; } else { sum = sum - i; } i = i + 1; } while (i < n);\n' | ./a2

test: test-assign test-if test-dowhile test-combined

.PHONY: all clean test test-assign test-if test-dowhile test-combined