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

    int writeIndex = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] != 0) {
            a[writeIndex] = a[i];
            writeIndex++;
        }
    }

    while (writeIndex < n) {
        a[writeIndex] = 0;
        writeIndex++;
    }

    for (int i = 0; i < n; i++) {
        printf("%s%d", i == 0 ? "" : " ", a[i]);
    }
    puts("");
    return 0;
}
