#include <stdio.h>
#include <ctype.h>

int main(void)
{
    int n;
    char items[1000][32];
    int firstSeen[2001];
    int offset = 1000;
    int balance = 0;
    int bestStart = 0;
    int bestLength = 0;

    if (scanf("%d", &n) != 1 || n < 1 || n > 1000) {
        return 1;
    }
    for (int i = 0; i < 2001; i++) {
        firstSeen[i] = -2;
    }
    firstSeen[offset] = -1;

    for (int i = 0; i < n; i++) {
        if (scanf("%31s", items[i]) != 1) {
            return 1;
        }

        unsigned char first = (unsigned char)items[i][0];
        if (isalpha(first) && items[i][1] == '\0') {
            balance++;
        } else {
            int digit = 0;
            if (first == '-' || first == '+') {
                digit++;
            }
            if (items[i][digit] == '\0') {
                return 1;
            }
            while (isdigit((unsigned char)items[i][digit])) {
                digit++;
            }
            if (items[i][digit] != '\0') {
                return 1;
            }
            balance--;
        }

        int slot = balance + offset;
        if (firstSeen[slot] == -2) {
            firstSeen[slot] = i;
        } else {
            int length = i - firstSeen[slot];
            if (length > bestLength) {
                bestStart = firstSeen[slot] + 1;
                bestLength = length;
            }
        }
    }

    if (bestLength == 0) {
        puts("-1");
        return 0;
    }

    for (int i = 0; i < bestLength; i++) {
        printf("%s%s", i == 0 ? "" : " ", items[bestStart + i]);
    }
    puts("");
    return 0;
}
