#include <stdio.h>

int main(void)
{
    int rows, columns;

    if (scanf("%d %d", &rows, &columns) != 2 ||
        rows != columns || rows < 1 || rows > 29 || rows % 2 == 0) {
        return 1;
    }

    int last = rows - 1;
    int middle = rows / 2;

    for (int row = 0; row < rows; row++) {
        int end = middle;
        if (row == 0 || row >= middle) {
            end = last;
        }

        for (int col = 0; col <= end; col++) {
            int star = row == middle || col == middle ||
                       (row == 0 && col > middle) ||
                       (col == last && row > middle) ||
                       (row == last && col < middle) ||
                       (col == 0 && row < middle);

            if (col > 0) {
                putchar(' ');
            }
            putchar(star ? '*' : ' ');
        }
        puts("");
    }
    return 0;
}
