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

    long long target;

    if (scanf("%lld", &target) != 1) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long sum = (long long)a[i] + a[j];
            if (sum == target) {
                printf("%d %d\n", i, j);
                return 0;
            }
        }
    }

    puts("-1");
    return 0;
}
