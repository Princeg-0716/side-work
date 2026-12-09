#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int row = 0; row < n; row++) {
        for (int space = 0; space < row; space++) {
            putchar(' ');
        }

        int stars = 2 * (n - row) - 1;
        for (int star = 0; star < stars; star++) {
            putchar('*');
        }
        puts("");
    }
    return 0;
}
