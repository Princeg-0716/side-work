#include <stdio.h>

int main(void)
{
    int rows;

    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 30) {
        return 1;
    }

    puts("1");
    for (int row = 2; row <= rows; row++) {
        int peak = 2 * row - 3;

        printf("1");
        for (int value = 3; value <= peak; value += 2) {
            printf(" * %d", value);
        }
        for (int value = peak - 2; value >= 1; value -= 2) {
            printf(" * %d", value);
        }
        if (peak == 1) {
            printf(" * 1");
        }
        puts("");
    }
    return 0;
}
