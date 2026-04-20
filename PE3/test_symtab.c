/* PE3 Test — symbol table demo */

typedef unsigned long u64;

struct Point {
    int x;
    int y;
};

enum Color { RED = 0, GREEN = 1, BLUE = 2 };

static int global_counter = 0;
extern double global_pi;

int add(int a, int b) {
    int result = a + b;
    global_counter++;
    return result;
}

void process(int n, double scale) {
    int i;
    double val;
    for (i = 0; i < n; i++) {
        val = i * scale;
        global_counter++;
    }
    if (n > 10) {
        int temp = n / 2;
        process(temp, scale);
    }
}

int main(void) {
    int a = 5, b = 8, c;
    double pi = 3.14159;
    int arr[10];
    int mat[3][3];
    unsigned long big = 0;

    c = add(a, b);

    switch (c) {
        case 13:
            a = 1;
            break;
        default:
            a = 0;
    }

    return 0;
}
