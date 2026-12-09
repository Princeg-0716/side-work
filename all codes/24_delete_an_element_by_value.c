#include <stdio.h>

int main(void)
{
    int n;
    int a[100];

    if (scanf("%d", &n) != 1 || n < 0 || n > 100) {
        return 1;
    }
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            return 1;
        }
    }

    int target;
    int index = -1;

    if (scanf("%d", &target) != 1) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        if (a[i] == target) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        puts("Element is not found");
        return 0;
    }

    for (int i = index; i < n - 1; i++) {
        a[i] = a[i + 1];
    }
    n--;

    for (int i = 0; i < n; i++) {
        printf("%s%d", i == 0 ? "" : " ", a[i]);
    }
    puts("");
    return 0;
}
