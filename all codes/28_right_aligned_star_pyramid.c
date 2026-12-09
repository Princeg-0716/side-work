#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int row = 1; row <= n; row++) {
        for (int space = 0; space < n - row; space++) {
            putchar(' ');
        }
        for (int star = 0; star < row; star++) {
            putchar('*');
        }
        puts("");
    }
    return 0;
}
