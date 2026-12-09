#include <stdio.h>
#include <ctype.h>
#include <limits.h>

int convert(const char input[], int fromBase, int toBase)
{
    const char digits[] = "0123456789ABCDEF";
    unsigned long long value = 0;
    char reversed[64];
    int length = 0;

    // Read the input digits to build the numeric value.
    for (int i = 0; input[i] != '\0'; i++) {
        int digit = 0;
        int upper = toupper((unsigned char)input[i]);

        while (digit < fromBase && digits[digit] != upper) {
            digit++;
        }
        if (digit == fromBase || value > (ULLONG_MAX - digit) / fromBase) {
            puts("Invalid or out-of-range number");
            return 0;
        }

        value = value * fromBase + digit;
    }

    // Write the value in the output base, starting from the last digit.
    do {
        reversed[length] = digits[value % toBase];
        length++;
        value /= toBase;
    } while (value > 0);

    for (int i = length - 1; i >= 0; i--) {
        putchar(reversed[i]);
    }
    puts("");
    return 0;
}

int main(void)
{
    int fromBase;
    char input[65];

    if (scanf("%d %64s", &fromBase, input) != 2 ||
        (fromBase != 10 && fromBase != 16)) {
        return 1;
    }

    int toBase;
    if (fromBase == 10) {
        toBase = 16;
    } else {
        toBase = 10;
    }

    convert(input, fromBase, toBase);
    return 0;
}
