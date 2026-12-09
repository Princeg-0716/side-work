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

    int left = 0;
    int right = n - 1;

    while (left < right) {
        int temporary = a[left];
        a[left] = a[right];
        a[right] = temporary;
        left++;
        right--;
    }

    for (int i = 0; i < n; i++) {
        printf("%s%d", i == 0 ? "" : " ", a[i]);
    }
    puts("");
    return 0;
}
