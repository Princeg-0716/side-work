#include <stdio.h>
#include <limits.h>

int main(void)
{
    unsigned long long number;
    int bits[sizeof(number) * CHAR_BIT];
    int count = 0;

    if (scanf("%llu", &number) != 1) {
        return 1;
    }

    do {
        bits[count] = number % 2;
        count++;
        number /= 2;
    } while (number > 0);

    for (int i = count - 1; i >= 0; i--) {
        printf("%d", bits[i]);
    }
    puts("");
    return 0;
}
