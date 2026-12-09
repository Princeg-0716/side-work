#include <stdio.h>

int main(void)
{
    int n, k;
    int count = 0;

    if (scanf("%d %d", &n, &k) != 2 || n <= 0 || k <= 0) {
        return 1;
    }

    for (long long factor = 1; factor <= n; factor++) {
        if (n % factor == 0) {
            count++;
            if (count == k) {
                printf("%lld\n", factor);
                return 0;
            }
        }
    }

    puts("-1");
    return 0;
}
