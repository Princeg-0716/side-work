#include <stdio.h>

int main(void)
{
    int rows;
    int triangle[20][20];

    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 20) {
        return 1;
    }

    for (int row = 0; row < rows; row++) {
        for (int space = 0; space < rows - row - 1; space++) {
            putchar(' ');
        }

        for (int col = 0; col <= row; col++) {
            if (col == 0 || col == row) {
                triangle[row][col] = 1;
            } else {
                triangle[row][col] =
                    triangle[row - 1][col - 1] + triangle[row - 1][col];
            }
            printf("%s%d", col == 0 ? "" : " ", triangle[row][col]);
        }
        puts("");
    }
    return 0;
}
