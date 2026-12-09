#include <stdio.h>
#include <stdlib.h>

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
        if (a[i] < 0) {
            return 1;
        }
        total += a[i];
    }
    if (total % n != 0) {
        puts("-1");
        return 0;
    }

    long long average = total / n;
    long long balance = 0;
    long long moves = 0;

    for (int i = 0; i < n; i++) {
        long long surplus = a[i] - average;
        balance += surplus;

        if (llabs(balance) > moves) {
            moves = llabs(balance);
        }
        if (surplus > moves) {
            moves = surplus;
        }
    }

    printf("%lld\n", moves);
    return 0;
}
