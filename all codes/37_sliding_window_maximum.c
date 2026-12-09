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

    if (scanf("%d", &k) != 1 || k < 1 || k > n) {
        return 1;
    }

    for (int start = 0; start <= n - k; start++) {
        int largest = a[start];

        for (int i = start + 1; i < start + k; i++) {
            if (a[i] > largest) {
                largest = a[i];
            }
        }

        printf("%s%d", start == 0 ? "" : " ", largest);
    }
    puts("");
    return 0;
}
