#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    int size = 2 * n - 1;
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            int ring = row;
            if (col < ring) {
                ring = col;
            }
            if (size - 1 - row < ring) {
                ring = size - 1 - row;
            }
            if (size - 1 - col < ring) {
                ring = size - 1 - col;
            }

            printf("%s%d", col == 0 ? "" : " ", n - ring);
        }
        puts("");
    }
    return 0;
}
