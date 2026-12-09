#include <stdio.h>

void printWings(int width, int total)
{
    int columns = 2 * total - 1;

    for (int col = 0; col < columns; col++) {
        if (col > 0) {
            putchar(' ');
        }
        if (col < width || col >= columns - width) {
            putchar('*');
        } else {
            putchar(' ');
        }
    }
    puts("");
}

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int row = 1; row <= n; row++) {
        printWings(row, n);
    }
    for (int row = n - 1; row >= 1; row--) {
        printWings(row, n);
    }
    return 0;
}
