#include <stdio.h>

int main(void)
{
    char binary[65];
    unsigned long long decimal = 0;

    if (scanf("%64s", binary) != 1) {
        return 1;
    }

    for (int i = 0; binary[i] != '\0'; i++) {
        if (binary[i] != '0' && binary[i] != '1') {
            puts("Invalid binary number");
            return 0;
        }

        int digit = binary[i] - '0';
        decimal = decimal * 2 + digit;
    }

    printf("%llu\n", decimal);
    return 0;
}
