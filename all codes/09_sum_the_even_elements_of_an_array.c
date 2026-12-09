#include <stdio.h>

int main(void)
{
    int n;
    int a[1000];

    if (scanf("%d", &n) != 1 || n < 1 || n > 1000) {
        return 1;
    }
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            return 1;
        }
    }

    long long total = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] % 2 == 0) {
            total += a[i];
        }
    }

    printf("%lld\n", total);
    return 0;
}
