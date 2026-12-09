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

    long long leftSum = 0;
    long long rightSum = 0;

    for (int i = 0; i < n; i++) {
        rightSum += a[i];
    }

    for (int i = 0; i < n; i++) {
        rightSum -= a[i];
        if (leftSum == rightSum) {
            printf("%d\n", i);
            return 0;
        }
        leftSum += a[i];
    }

    puts("Pivot index not found");
    return 0;
}
