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

    for (int i = 1; i < n; i += 2) {
        int largest = i;

        if (a[i - 1] > a[largest]) {
            largest = i - 1;
        }
        if (i + 1 < n && a[i + 1] > a[largest]) {
            largest = i + 1;
        }

        int temporary = a[i];
        a[i] = a[largest];
        a[largest] = temporary;
    }

    for (int i = 0; i < n; i++) {
        printf("%s%d", i == 0 ? "" : " ", a[i]);
    }
    puts("");
    return 0;
}
