#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 54) {
        return 1;
    }

    const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            int ring = row;
            if (col < ring) {
                ring = col;
            }
            if (n - 1 - row < ring) {
                ring = n - 1 - row;
            }
            if (n - 1 - col < ring) {
                ring = n - 1 - col;
            }

            if (col > 0) {
                putchar(' ');
            }
            if (ring == 0) {
                printf("%d", row + 1);
            } else {
                putchar(letters[ring - 1]);
            }
        }
        puts("");
    }
    return 0;
}
