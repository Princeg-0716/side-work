#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int star = 0; star < 2 * n - 1; star++) {
        putchar('*');
    }
    puts("");

    for (int width = n - 1; width >= 1; width--) {
        for (int star = 0; star < width; star++) {
            putchar('*');
        }
        for (int space = 0; space < 2 * (n - width) - 1; space++) {
            putchar(' ');
        }
        for (int star = 0; star < width; star++) {
            putchar('*');
        }
        puts("");
    }
    return 0;
}
