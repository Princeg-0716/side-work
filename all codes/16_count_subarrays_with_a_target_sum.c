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
    int count = 0;

    if (scanf("%lld", &target) != 1) {
        return 1;
    }

    for (int start = 0; start < n; start++) {
        long long sum = 0;

        for (int end = start; end < n; end++) {
            sum += a[end];
            if (sum == target) {
                count++;
            }
        }
    }

    printf("%d\n", count);
    return 0;
}
