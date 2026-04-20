/* PE1 Test: representative C program */
#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define SQ(x) ((x)*(x))

typedef unsigned long long u64;

typedef struct Node {
    int   data;
    float weight;
    struct Node *next;
} Node;

enum Color { RED = 0, GREEN, BLUE };

// Recursive factorial
long long factorial(int n) {
    if (n <= 1) return 1LL;
    return n * factorial(n - 1);
}

int main(void) {
    int    a = 5, b = 0377, c = 0xFF;
    double pi = 3.14159265358979;
    char   ch = '\n';
    char  *msg = "Hello, World!\t";
    u64    big = 18446744073709551615ULL;

    for (int i = 0; i < MAX; i++) {
        if (i % 2 == 0) {
            printf("Even: %d\n", i);
        } else {
            printf("Odd:  %d\n", i);
        }
    }

    int arr[10][10];
    arr[0][0] = SQ(3);

    switch (a) {
        case 1:  break;
        case 5:  a >>= 1; break;
        default: a += b;
    }

    do {
        b--;
    } while (b > 0);

    int x = (a >= 0) ? a : -a;   /* ternary + bitwise */
    x &= 0x0F;
    x |= 0x80;
    x ^= 0xFF;

    return EXIT_SUCCESS;
}
