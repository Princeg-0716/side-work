#include <stdio.h>

int main(void)
{
    int n;
    int a[101];

    if (scanf("%d", &n) != 1 || n < 0 || n > 100) {
        return 1;
    }
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            return 1;
        }
    }

    int position, value;

    if (scanf("%d %d", &position, &value) != 2 ||
        position < 1 || position > n + 1) {
        return 1;
    }

    int index = position - 1;
    for (int i = n; i > index; i--) {
        a[i] = a[i - 1];
    }
    a[index] = value;
    n++;

    for (int i = 0; i < n; i++) {
        printf("%s%d", i == 0 ? "" : " ", a[i]);
    }
    puts("");
    return 0;
}
