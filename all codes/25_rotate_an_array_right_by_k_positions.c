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
    int rotated[1000];

    if (scanf("%d", &k) != 1 || k < 0) {
        return 1;
    }

    k %= n;
    for (int i = 0; i < n; i++) {
        int destination = (i + k) % n;
        rotated[destination] = a[i];
    }

    for (int i = 0; i < n; i++) {
        printf("%s%d", i == 0 ? "" : " ", rotated[i]);
    }
    puts("");
    return 0;
}
