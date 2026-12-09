#include <stdio.h>

int main(void)
{
    int rows;
    int triangle[30][30];
    int number = 1;

    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 30) {
        return 1;
    }

    for (int column = 0; column < rows; column++) {
        for (int row = column; row < rows; row++) {
            triangle[row][column] = number;
            number++;
        }
    }

    for (int row = 0; row < rows; row++) {
        for (int column = 0; column <= row; column++) {
            printf("%s%d", column == 0 ? "" : " ", triangle[row][column]);
        }
        puts("");
    }
    return 0;
}
