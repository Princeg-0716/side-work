#include <stdio.h>

int main(void)
{
    char input[65];

    if (scanf("%64s", input) != 1) {
        return 1;
    }

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            puts("Invalid decimal number");
            return 0;
        }
    }

    for (int i = 0; input[i] != '\0'; i++) {
        int digit = input[i] - '0';

        if (i > 0) {
            printf(" ");
        }
        for (int bit = 3; bit >= 0; bit--) {
            printf("%d", (digit >> bit) & 1);
        }
    }
    puts("");
    return 0;
}
