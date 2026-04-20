/* PE2 + Assignment 1 – test program covering all required constructs */

int a = 5, b, c, d = 10;
float x = 3.14;
char ch = 'A';
double pi = 3.14159;

/* Array declarations */
int arr[15];
int mat[10][10];
int cube[1][2][3][4];
int p[4][4], q[5];

/* for with comma expressions (Assignment 1) */
int i;
int j;

for (i = 0, j = 0; i < 10 && j < 10; i++, j++) {
    arr[i] = i * 2;
}

/* while statement */
while (a > 0) {
    a--;
};

/* switch statement (Assignment 1) */
switch (b) {
    case 1:
        c = 10;
        break;
    case 2:
        c = 20;
        break;
    default:
        c = 0;
        break;
}

/* if-else */
if (a == 0) {
    b = 1;
} else {
    b = 2;
}

/* do-while */
do {
    d--;
} while (d > 0);

/* nested blocks */
if (c > 5) {
    if (d < 10) {
        c = d + 1;
    }
}
