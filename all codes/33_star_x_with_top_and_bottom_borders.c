#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int row = 0; row < n; row++) {
        int last = row;
        if (row == 0 || row == n - 1) {
            last = n - 1;
        } else if (n - 1 - row > last) {
            last = n - 1 - row;
        }

        for (int col = 0; col <= last; col++) {
            if (col > 0) {
                putchar(' ');
            }
            if (row == 0 || row == n - 1 || row == col || row + col == n - 1) {
                putchar('*');
            } else {
                putchar(' ');
            }
        }
        puts("");
    }
    return 0;
}
