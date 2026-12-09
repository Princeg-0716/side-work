#include <stdio.h>

long long gcd(long long a, long long b)
{
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

int main(void)
{
    long long a, b;

    if (scanf("%lld %lld", &a, &b) != 2 ||
        a < 0 || b < 0 || a > 2147483647LL || b > 2147483647LL) {
        return 1;
    }

    long long divisor = gcd(a, b);
    long long multiple = 0;
    if (divisor != 0) {
        multiple = (a / divisor) * b;
    }

    printf("GCD (HCF): %lld\nLCM: %lld\n", divisor, multiple);
    return 0;
}
