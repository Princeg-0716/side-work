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

    int k;
    long long sum = 0;

    if (scanf("%d", &k) != 1 || k < 1 || k > n) {
        return 1;
    }

    for (int i = 0; i < k; i++) {
        sum += a[i];
    }

    long long best = sum;
    for (int i = k; i < n; i++) {
        sum -= a[i - k];
        sum += a[i];
        if (sum > best) {
            best = sum;
        }
    }

    printf("%lld\n", best);
    return 0;
}
