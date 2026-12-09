#include <stdio.h>

int main(void)
{
    int rows;

    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 9) {
        return 1;
    }

    for (int row = 1; row <= rows; row++) {
        for (int column = 1; column <= row; column++) {
            printf("%s%d", column == 1 ? "" : " ", column);
        }
        puts("");
    }
    return 0;
}
