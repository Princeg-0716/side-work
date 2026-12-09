#include <stdio.h>

static int length;

int searchAt(int a[], int target, int index)
{
    if (index == length) {
        return 0;
    }
    if (a[index] == target) {
        return 1;
    }
    return searchAt(a, target, index + 1);
}

int isInArray(int a[], int target)
{
    return searchAt(a, target, 0);
}

int main(void)
{
    int a[1000];
    int target;
    int n;

    if (scanf("%d", &n) != 1 || n < 0 || n > 1000) {
        return 1;
    }
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            return 1;
        }
    }
    if (scanf("%d", &target) != 1) {
        return 1;
    }

    length = n;
    printf("%d\n", isInArray(a, target));
    return 0;
}
