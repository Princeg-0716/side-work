# C Programming Test Workbook

40 standalone C programs in study order. Programs 1–4 are the first pass for your 6/10 target. Programs 5–8 finish covering the previous paper. The rest are practice variations.

## How to run an exercise

Each program has its own `main`. Copy one code block into its own `.c` file, or extract the matching file from `C_Programming_Test_Programs.zip`. Compile one file at a time. Example for GCC in Windows PowerShell.

```powershell
gcc -std=c11 -Wall -Wextra 01_decimal_to_binary.c -o exercise.exe
.\exercise.exe
```

Once the program starts, type or paste the example input and press Enter. Spaces and newlines both separate numbers. Most array inputs start with the length, then the elements, then any extra value shown. Unless stated otherwise, positions printed by the programs start at zero and numeric conversion inputs are nonnegative.

## C basics you will use

- `scanf("%d", &n)` reads an integer into `n`. The `&` gives `scanf` the variable's address. Returning 1 usually means the input failed the checks.
- `a[i]` accesses the element at index `i`. An array with `n` elements uses indices 0 through `n - 1`.
- `x % y` gives the remainder of integer division. `x / y` drops the fractional part when both operands are integers.
- An outer loop can choose a row or starting index. An inner loop can print its columns or inspect the elements after that index.
- Try the sample, then change one value and trace the variables on paper before running it again.

## Contents

1. Decimal to binary (Previous paper Q1)
2. GCD, HCF and LCM of two numbers (Previous paper Q2 and the TA list)
3. Next greater element to the right (Company Q21 and previous paper Q4)
4. Binary to decimal (Basic Q17)
5. Simple number triangle (Basic Q24)
6. Column-filled number triangle (Previous paper Q3)
7. First pivot index (Company Q30)
8. All equilibrium indices (Previous paper Q5)
9. Sum the even elements of an array (Basic Q30)
10. Find two elements with a given sum (Company Q25)
11. Count all pairs with a given sum (Basic Q37)
12. Find the kth factor (Company Q22)
13. Symmetric number triangle (Basic Q28)
14. Pascal's triangle (Company Q39)
15. Maximum sum of a subarray of size k (Company Q33)
16. Count subarrays with a target sum (Company Q68)
17. Decimal and octal in both directions (Basic Q20)
18. Decimal and hexadecimal in both directions (Basic Q21)
19. Octal to hexadecimal (Basic Q18)
20. Hexadecimal to octal (Basic Q19)
21. Decimal to binary-coded decimal (Basic Q16)
22. Recursive array search (Basic Q33)
23. Insert an element at a position (Basic Q31)
24. Delete an element by value (Basic Q32)
25. Rotate an array right by k positions (Basic Q35)
26. Reverse an array in place (Company Q43)
27. Move zeros to the end (Company Q64)
28. Right-aligned star pyramid (Company Q32)
29. Butterfly pattern (Company Q16)
30. Inverted star triangle (Basic Q25)
31. Split star pattern (Basic Q26)
32. Concentric number square (Basic Q27)
33. Star X with top and bottom borders (Basic Q29)
34. Odd-sized hooked-cross grid pattern (Company Q38)
35. Square with a number border and letter rings (Company Q63)
36. Super Washing Machines (DSA Q29)
37. Sliding-window maximum (DSA Q35)
38. Magic Index (Cracking the Coding Interview 8.3)
39. Peaks and valleys (Cracking the Coding Interview 10.11)
40. Longest subarray with equal letters and numbers (Cracking the Coding Interview 17.5)

## First priority

### 01. Decimal to binary

**Question source** — Previous paper Q1

Divide by 2 repeatedly. Each remainder is the next binary digit from the right. Store the remainders, then print from the last one back. With 11, the remainders are 1, 1, 0, 1.

**Source file** — `01_decimal_to_binary.c`

```c
#include <stdio.h>
#include <limits.h>

int main(void)
{
    unsigned long long number;
    int bits[sizeof(number) * CHAR_BIT];
    int count = 0;

    if (scanf("%llu", &number) != 1) {
        return 1;
    }

    do {
        bits[count] = number % 2;
        count++;
        number /= 2;
    } while (number > 0);

    for (int i = count - 1; i >= 0; i--) {
        printf("%d", bits[i]);
    }
    puts("");
    return 0;
}
```

**Example input**

```text
11
```

**Example output**

```text
1011
```

### 02. GCD, HCF and LCM of two numbers

**Question source** — Previous paper Q2 and the TA list

GCD and HCF both mean the largest common divisor. Replace (a, b) with (b, a % b) until b becomes zero. For 4 and 6 the last nonzero value is 2. Divide by the GCD before multiplying to calculate LCM. This program accepts nonnegative 32-bit integers and uses the common programming convention that LCM is 0 if either input is 0.

**Source file** — `02_gcd_hcf_and_lcm_of_two_numbers.c`

```c
#include <stdio.h>

long long gcd(long long a, long long b)
{
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

int main(void)
{
    long long a, b;

    if (scanf("%lld %lld", &a, &b) != 2 ||
        a < 0 || b < 0 || a > 2147483647LL || b > 2147483647LL) {
        return 1;
    }

    long long divisor = gcd(a, b);
    long long multiple = 0;
    if (divisor != 0) {
        multiple = (a / divisor) * b;
    }

    printf("GCD (HCF): %lld\nLCM: %lld\n", divisor, multiple);
    return 0;
}
```

**Example input**

```text
4 6
```

**Example output**

```text
GCD (HCF): 2
LCM: 12
```

### 03. Next greater element to the right

**Question source** — Company Q21 and previous paper Q4

For each index i, start j at i + 1. As soon as a[j] is strictly greater, save it and break. This gives the nearest qualifying value. For 4 in the example, the answer is 5.

**Source file** — `03_next_greater_element_to_the_right.c`

```c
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

    for (int i = 0; i < n; i++) {
        int nextGreater = -1;

        for (int j = i + 1; j < n; j++) {
            if (a[j] > a[i]) {
                nextGreater = a[j];
                break;
            }
        }

        printf("%s%d", i == 0 ? "" : " ", nextGreater);
    }
    puts("");
    return 0;
}
```

**Example input**

```text
6
4 5 2 10 8 12
```

**Example output**

```text
5 10 10 12 12 -1
```

### 04. Binary to decimal

**Question source** — Basic Q17

Read the digits as text so leading zeroes are allowed. Start at zero. For each new digit, double the current value and add the digit. For 1011, the running values are 1, 2, 5 and 11.

**Source file** — `04_binary_to_decimal.c`

```c
#include <stdio.h>

int main(void)
{
    char binary[65];
    unsigned long long decimal = 0;

    if (scanf("%64s", binary) != 1) {
        return 1;
    }

    for (int i = 0; binary[i] != '\0'; i++) {
        if (binary[i] != '0' && binary[i] != '1') {
            puts("Invalid binary number");
            return 0;
        }

        int digit = binary[i] - '0';
        decimal = decimal * 2 + digit;
    }

    printf("%llu\n", decimal);
    return 0;
}
```

**Example input**

```text
1011
```

**Example output**

```text
11
```

## Finish covering the previous paper

### 05. Simple number triangle

**Question source** — Basic Q24

The outer loop picks the row. The inner loop prints from 1 to that row number. The optional exercise range is 1 to 9 rows so every printed value is one digit.

**Source file** — `05_simple_number_triangle.c`

```c
#include <stdio.h>

int main(void)
{
    int rows;

    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 9) {
        return 1;
    }

    for (int row = 1; row <= rows; row++) {
        for (int column = 1; column <= row; column++) {
            printf("%s%d", column == 1 ? "" : " ", column);
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
4
```

**Example output**

```text
1
1 2
1 2 3
1 2 3 4
```

### 06. Column-filled number triangle

**Question source** — Previous paper Q3

Fill a 2D array column by column, starting each column at the diagonal. With five rows, column 0 gets 1 to 5 and column 1 gets 6 to 9. Then print the lower triangle row by row. For the fixed test pattern, use 5.

**Source file** — `06_column_filled_number_triangle.c`

```c
#include <stdio.h>

int main(void)
{
    int rows;
    int triangle[30][30];
    int number = 1;

    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 30) {
        return 1;
    }

    for (int column = 0; column < rows; column++) {
        for (int row = column; row < rows; row++) {
            triangle[row][column] = number;
            number++;
        }
    }

    for (int row = 0; row < rows; row++) {
        for (int column = 0; column <= row; column++) {
            printf("%s%d", column == 0 ? "" : " ", triangle[row][column]);
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
5
```

**Example output**

```text
1
2 6
3 7 10
4 8 11 13
5 9 12 14 15
```

### 07. First pivot index

**Question source** — Company Q30

Start rightSum at the total and leftSum at zero. At each index, subtract the current value from rightSum before comparing. Add it to leftSum after comparing. Return immediately on the first match, as this worksheet asks.

**Source file** — `07_first_pivot_index.c`

```c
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

    long long leftSum = 0;
    long long rightSum = 0;

    for (int i = 0; i < n; i++) {
        rightSum += a[i];
    }

    for (int i = 0; i < n; i++) {
        rightSum -= a[i];
        if (leftSum == rightSum) {
            printf("%d\n", i);
            return 0;
        }
        leftSum += a[i];
    }

    puts("Pivot index not found");
    return 0;
}
```

**Example input**

```text
6
1 7 3 6 5 6
```

**Example output**

```text
3
```

### 08. All equilibrium indices

**Question source** — Previous paper Q5

Use the same two sums as the pivot exercise. Keep scanning after each match and remember whether you printed anything. Indices start at zero. The written rule makes both 3 and 6 qualify for the paper’s sample because an empty side has sum 0.

**Source file** — `08_all_equilibrium_indices.c`

```c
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

    long long leftSum = 0;
    long long rightSum = 0;
    int found = 0;

    for (int i = 0; i < n; i++) {
        rightSum += a[i];
    }

    for (int i = 0; i < n; i++) {
        rightSum -= a[i];
        if (leftSum == rightSum) {
            printf("%s%d", found ? " " : "", i);
            found = 1;
        }
        leftSum += a[i];
    }

    if (!found) {
        printf("-1");
    }
    puts("");
    return 0;
}
```

**Example input**

```text
7
-7 1 5 2 -4 3 0
```

**Example output**

```text
3 6
```

## Extra practice

### 09. Sum the even elements of an array

**Question source** — Basic Q30

Walk through the array once. A value is even when dividing by 2 leaves remainder 0. Add it to the total, including negative even values.

**Source file** — `09_sum_the_even_elements_of_an_array.c`

```c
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

    long long total = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] % 2 == 0) {
            total += a[i];
        }
    }

    printf("%lld\n", total);
    return 0;
}
```

**Example input**

```text
5
2 7 4 -6 3
```

**Example output**

```text
0
```

### 10. Find two elements with a given sum

**Question source** — Company Q25

For each i, try all j greater than i. This checks each pair of positions once. Print the zero-based indices of the first pair, as the worksheet asks. Its input guarantees a solution. The program prints -1 if given an input with no pair.

**Source file** — `10_find_two_elements_with_a_given_sum.c`

```c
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

    long long target;

    if (scanf("%lld", &target) != 1) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long sum = (long long)a[i] + a[j];
            if (sum == target) {
                printf("%d %d\n", i, j);
                return 0;
            }
        }
    }

    puts("-1");
    return 0;
}
```

**Example input**

```text
5
2 4 10 6 7
6
```

**Example output**

```text
0 1
```

### 11. Count all pairs with a given sum

**Question source** — Basic Q37

Use the same i and j loops, but increase a counter for every match. Equal values at different indices can produce distinct pairs. Both copies of 1 in the example pair with 5.

**Source file** — `11_count_all_pairs_with_a_given_sum.c`

```c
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

    long long target;

    if (scanf("%lld", &target) != 1) {
        return 1;
    }
    int count = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long sum = (long long)a[i] + a[j];
            if (sum == target) {
                count++;
            }
        }
    }

    printf("%d\n", count);
    return 0;
}
```

**Example input**

```text
4
1 5 7 1
6
```

**Example output**

```text
2
```

### 12. Find the kth factor

**Question source** — Company Q22

Check possible factors in ascending order. Every time the remainder is 0, count another factor. Stop when the counter reaches k. The factors of 12 are 1, 2, 3, 4, 6 and 12. This simple version tries every candidate.

**Source file** — `12_find_the_kth_factor.c`

```c
#include <stdio.h>

int main(void)
{
    int n, k;
    int count = 0;

    if (scanf("%d %d", &n, &k) != 2 || n <= 0 || k <= 0) {
        return 1;
    }

    for (long long factor = 1; factor <= n; factor++) {
        if (n % factor == 0) {
            count++;
            if (count == k) {
                printf("%lld\n", factor);
                return 0;
            }
        }
    }

    puts("-1");
    return 0;
}
```

**Example input**

```text
12 5
```

**Example output**

```text
6
```

### 13. Symmetric number triangle

**Question source** — Basic Q28

The first row is 1. For later rows, print odd numbers from 1 up to 2 × row − 3, then back down to 1. Print a star between each pair of values.

**Source file** — `13_symmetric_number_triangle.c`

```c
#include <stdio.h>

int main(void)
{
    int rows;

    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 30) {
        return 1;
    }

    puts("1");
    for (int row = 2; row <= rows; row++) {
        int peak = 2 * row - 3;

        printf("1");
        for (int value = 3; value <= peak; value += 2) {
            printf(" * %d", value);
        }
        for (int value = peak - 2; value >= 1; value -= 2) {
            printf(" * %d", value);
        }
        if (peak == 1) {
            printf(" * 1");
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
4
```

**Example output**

```text
1
1 * 1
1 * 3 * 1
1 * 3 * 5 * 3 * 1
```

### 14. Pascal's triangle

**Question source** — Company Q39

The edges are 1. Every interior number is the sum of the two numbers above it. This version uses spaces between values, which keeps rows readable once values have multiple digits.

**Source file** — `14_pascal_s_triangle.c`

```c
#include <stdio.h>

int main(void)
{
    int rows;
    int triangle[20][20];

    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 20) {
        return 1;
    }

    for (int row = 0; row < rows; row++) {
        for (int space = 0; space < rows - row - 1; space++) {
            putchar(' ');
        }

        for (int col = 0; col <= row; col++) {
            if (col == 0 || col == row) {
                triangle[row][col] = 1;
            } else {
                triangle[row][col] =
                    triangle[row - 1][col - 1] + triangle[row - 1][col];
            }
            printf("%s%d", col == 0 ? "" : " ", triangle[row][col]);
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
5
```

**Example output**

```text
    1
   1 1
  1 2 1
 1 3 3 1
1 4 6 4 1
```

### 15. Maximum sum of a subarray of size k

**Question source** — Company Q33

Sum the first k elements. To move the window one place right, subtract the element leaving and add the element entering. Initialise best from the first full window so all-negative inputs work.

**Source file** — `15_maximum_sum_of_a_subarray_of_size_k.c`

```c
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
    long long sum = 0;

    if (scanf("%d", &k) != 1 || k < 1 || k > n) {
        return 1;
    }

    for (int i = 0; i < k; i++) {
        sum += a[i];
    }

    long long best = sum;
    for (int i = k; i < n; i++) {
        sum -= a[i - k];
        sum += a[i];
        if (sum > best) {
            best = sum;
        }
    }

    printf("%lld\n", best);
    return 0;
}
```

**Example input**

```text
6
2 1 5 1 3 2
3
```

**Example output**

```text
9
```

### 16. Count subarrays with a target sum

**Question source** — Company Q68

Choose a start position, set sum to zero and extend the end position one step at a time. Add one element per step and count each match. This works even with negative numbers, because the loop checks every end position.

**Source file** — `16_count_subarrays_with_a_target_sum.c`

```c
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

    long long target;
    int count = 0;

    if (scanf("%lld", &target) != 1) {
        return 1;
    }

    for (int start = 0; start < n; start++) {
        long long sum = 0;

        for (int end = start; end < n; end++) {
            sum += a[end];
            if (sum == target) {
                count++;
            }
        }
    }

    printf("%d\n", count);
    return 0;
}
```

**Example input**

```text
3
1 1 1
2
```

**Example output**

```text
2
```

## More number conversions

### 17. Decimal and octal in both directions

**Question source** — Basic Q20

Enter the input base (10 or 8) followed by the number. Build the value by multiplying the running total by the input base and adding each digit. Divide by the output base repeatedly to get the new digits from right to left.

**Source file** — `17_decimal_and_octal_in_both_directions.c`

```c
#include <stdio.h>
#include <ctype.h>
#include <limits.h>

int convert(const char input[], int fromBase, int toBase)
{
    const char digits[] = "0123456789ABCDEF";
    unsigned long long value = 0;
    char reversed[64];
    int length = 0;

    // Read the input digits to build the numeric value.
    for (int i = 0; input[i] != '\0'; i++) {
        int digit = 0;
        int upper = toupper((unsigned char)input[i]);

        while (digit < fromBase && digits[digit] != upper) {
            digit++;
        }
        if (digit == fromBase || value > (ULLONG_MAX - digit) / fromBase) {
            puts("Invalid or out-of-range number");
            return 0;
        }

        value = value * fromBase + digit;
    }

    // Write the value in the output base, starting from the last digit.
    do {
        reversed[length] = digits[value % toBase];
        length++;
        value /= toBase;
    } while (value > 0);

    for (int i = length - 1; i >= 0; i--) {
        putchar(reversed[i]);
    }
    puts("");
    return 0;
}

int main(void)
{
    int fromBase;
    char input[65];

    if (scanf("%d %64s", &fromBase, input) != 2 ||
        (fromBase != 10 && fromBase != 8)) {
        return 1;
    }

    int toBase;
    if (fromBase == 10) {
        toBase = 8;
    } else {
        toBase = 10;
    }

    convert(input, fromBase, toBase);
    return 0;
}
```

**Example input**

```text
10 83
```

**Example output**

```text
123
```

### 18. Decimal and hexadecimal in both directions

**Question source** — Basic Q21

Enter base 10 or 16 followed by the number. In hexadecimal, A stands for 10 and F stands for 15. The input can use lowercase, too.

**Source file** — `18_decimal_and_hexadecimal_in_both_directions.c`

```c
#include <stdio.h>
#include <ctype.h>
#include <limits.h>

int convert(const char input[], int fromBase, int toBase)
{
    const char digits[] = "0123456789ABCDEF";
    unsigned long long value = 0;
    char reversed[64];
    int length = 0;

    // Read the input digits to build the numeric value.
    for (int i = 0; input[i] != '\0'; i++) {
        int digit = 0;
        int upper = toupper((unsigned char)input[i]);

        while (digit < fromBase && digits[digit] != upper) {
            digit++;
        }
        if (digit == fromBase || value > (ULLONG_MAX - digit) / fromBase) {
            puts("Invalid or out-of-range number");
            return 0;
        }

        value = value * fromBase + digit;
    }

    // Write the value in the output base, starting from the last digit.
    do {
        reversed[length] = digits[value % toBase];
        length++;
        value /= toBase;
    } while (value > 0);

    for (int i = length - 1; i >= 0; i--) {
        putchar(reversed[i]);
    }
    puts("");
    return 0;
}

int main(void)
{
    int fromBase;
    char input[65];

    if (scanf("%d %64s", &fromBase, input) != 2 ||
        (fromBase != 10 && fromBase != 16)) {
        return 1;
    }

    int toBase;
    if (fromBase == 10) {
        toBase = 16;
    } else {
        toBase = 10;
    }

    convert(input, fromBase, toBase);
    return 0;
}
```

**Example input**

```text
10 255
```

**Example output**

```text
FF
```

### 19. Octal to hexadecimal

**Question source** — Basic Q18

Use 8 as the input base and 16 as the output base. For 17 in octal, the numeric value is 1 × 8 + 7 = 15, so the hexadecimal result is F.

**Source file** — `19_octal_to_hexadecimal.c`

```c
#include <stdio.h>
#include <ctype.h>
#include <limits.h>

int convert(const char input[], int fromBase, int toBase)
{
    const char digits[] = "0123456789ABCDEF";
    unsigned long long value = 0;
    char reversed[64];
    int length = 0;

    // Read the input digits to build the numeric value.
    for (int i = 0; input[i] != '\0'; i++) {
        int digit = 0;
        int upper = toupper((unsigned char)input[i]);

        while (digit < fromBase && digits[digit] != upper) {
            digit++;
        }
        if (digit == fromBase || value > (ULLONG_MAX - digit) / fromBase) {
            puts("Invalid or out-of-range number");
            return 0;
        }

        value = value * fromBase + digit;
    }

    // Write the value in the output base, starting from the last digit.
    do {
        reversed[length] = digits[value % toBase];
        length++;
        value /= toBase;
    } while (value > 0);

    for (int i = length - 1; i >= 0; i--) {
        putchar(reversed[i]);
    }
    puts("");
    return 0;
}

int main(void)
{
    char input[65];

    if (scanf("%64s", input) != 1) {
        return 1;
    }

    convert(input, 8, 16);
    return 0;
}
```

**Example input**

```text
17
```

**Example output**

```text
F
```

### 20. Hexadecimal to octal

**Question source** — Basic Q19

Use 16 as the input base and 8 as the output base. FF is 255 in decimal. The octal representation is 377.

**Source file** — `20_hexadecimal_to_octal.c`

```c
#include <stdio.h>
#include <ctype.h>
#include <limits.h>

int convert(const char input[], int fromBase, int toBase)
{
    const char digits[] = "0123456789ABCDEF";
    unsigned long long value = 0;
    char reversed[64];
    int length = 0;

    // Read the input digits to build the numeric value.
    for (int i = 0; input[i] != '\0'; i++) {
        int digit = 0;
        int upper = toupper((unsigned char)input[i]);

        while (digit < fromBase && digits[digit] != upper) {
            digit++;
        }
        if (digit == fromBase || value > (ULLONG_MAX - digit) / fromBase) {
            puts("Invalid or out-of-range number");
            return 0;
        }

        value = value * fromBase + digit;
    }

    // Write the value in the output base, starting from the last digit.
    do {
        reversed[length] = digits[value % toBase];
        length++;
        value /= toBase;
    } while (value > 0);

    for (int i = length - 1; i >= 0; i--) {
        putchar(reversed[i]);
    }
    puts("");
    return 0;
}

int main(void)
{
    char input[65];

    if (scanf("%64s", input) != 1) {
        return 1;
    }

    convert(input, 16, 8);
    return 0;
}
```

**Example input**

```text
FF
```

**Example output**

```text
377
```

### 21. Decimal to binary-coded decimal

**Question source** — Basic Q16

BCD represents each decimal digit using a four-bit group. For example, 2 becomes 0010 and 9 becomes 1001. Bit positions 3 down to 0 are printed for each digit.

**Source file** — `21_decimal_to_binary_coded_decimal.c`

```c
#include <stdio.h>

int main(void)
{
    char input[65];

    if (scanf("%64s", input) != 1) {
        return 1;
    }

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            puts("Invalid decimal number");
            return 0;
        }
    }

    for (int i = 0; input[i] != '\0'; i++) {
        int digit = input[i] - '0';

        if (i > 0) {
            printf(" ");
        }
        for (int bit = 3; bit >= 0; bit--) {
            printf("%d", (digit >> bit) & 1);
        }
    }
    puts("");
    return 0;
}
```

**Example input**

```text
29
```

**Example output**

```text
0010 1001
```

## Array manipulation

### 22. Recursive array search

**Question source** — Basic Q33

The worksheet gives a two-argument function. Store the input length once so that function can pass it to a recursive helper. The helper checks one index at a time. Reaching the length means the target is absent. This version prints 1 for found and 0 otherwise.

**Source file** — `22_recursive_array_search.c`

```c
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
```

**Example input**

```text
5
8 4 9 1 6
9
```

**Example output**

```text
1
```

### 23. Insert an element at a position

**Question source** — Basic Q31

Enter the array, then a 1-based position and the new value. Shift values one step right, working backwards so each original value survives. The array has one spare slot.

**Source file** — `23_insert_an_element_at_a_position.c`

```c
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
```

**Example input**

```text
4
10 20 30 40
3 99
```

**Example output**

```text
10 20 99 30 40
```

### 24. Delete an element by value

**Question source** — Basic Q32

Search for the first occurrence of the value. If found, shift all later values left and reduce the logical length. This version deletes one occurrence per run.

**Source file** — `24_delete_an_element_by_value.c`

```c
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
```

**Example input**

```text
5
4 8 2 8 7
8
```

**Example output**

```text
4 2 8 7
```

### 25. Rotate an array right by k positions

**Question source** — Basic Q35

Use k % n because n rotations bring you back to the start. Move each value from index i to (i + k) % n in a second array, then print the result.

**Source file** — `25_rotate_an_array_right_by_k_positions.c`

```c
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
```

**Example input**

```text
7
1 2 3 4 5 6 7
3
```

**Example output**

```text
5 6 7 1 2 3 4
```

### 26. Reverse an array in place

**Question source** — Company Q43

Swap the first and last values. Then move both indices toward the middle and repeat while the left index is smaller than the right index.

**Source file** — `26_reverse_an_array_in_place.c`

```c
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
```

**Example input**

```text
6
1 4 3 2 6 5
```

**Example output**

```text
5 6 2 3 4 1
```

### 27. Move zeros to the end

**Question source** — Company Q64

Use i to read each value and writeIndex to mark the next place for a nonzero value. After copying the nonzeros forward in order, fill the remaining positions with zero. Everything happens in the original array.

**Source file** — `27_move_zeros_to_the_end.c`

```c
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
```

**Example input**

```text
5
0 1 0 3 12
```

**Example output**

```text
1 3 12 0 0
```

## More pattern questions

### 28. Right-aligned star pyramid

**Question source** — Company Q32

For row r, print n − r leading spaces and then r stars. For five rows this builds the right-aligned staircase shown in the worksheet.

**Source file** — `28_right_aligned_star_pyramid.c`

```c
#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int row = 1; row <= n; row++) {
        for (int space = 0; space < n - row; space++) {
            putchar(' ');
        }
        for (int star = 0; star < row; star++) {
            putchar('*');
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
5
```

**Example output**

```text
    *
   **
  ***
 ****
*****
```

### 29. Butterfly pattern

**Question source** — Company Q16

Use a grid with 2 × n − 1 columns, just like the worksheet. Each wing starts at an edge. Print widths 1 to n, then n − 1 back to 1. At width n the two wings overlap by one star, giving a single full-width centre row.

**Source file** — `29_butterfly_pattern.c`

```c
#include <stdio.h>

void printWings(int width, int total)
{
    int columns = 2 * total - 1;

    for (int col = 0; col < columns; col++) {
        if (col > 0) {
            putchar(' ');
        }
        if (col < width || col >= columns - width) {
            putchar('*');
        } else {
            putchar(' ');
        }
    }
    puts("");
}

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int row = 1; row <= n; row++) {
        printWings(row, n);
    }
    for (int row = n - 1; row >= 1; row--) {
        printWings(row, n);
    }
    return 0;
}
```

**Example input**

```text
4
```

**Example output**

```text
*           *
* *       * *
* * *   * * *
* * * * * * *
* * *   * * *
* *       * *
*           *
```

### 30. Inverted star triangle

**Question source** — Basic Q25

For row r starting at zero, print r leading spaces and 2 × (n − r) − 1 stars. The row loses two stars and shifts right one position each time.

**Source file** — `30_inverted_star_triangle.c`

```c
#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int row = 0; row < n; row++) {
        for (int space = 0; space < row; space++) {
            putchar(' ');
        }

        int stars = 2 * (n - row) - 1;
        for (int star = 0; star < stars; star++) {
            putchar('*');
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
5
```

**Example output**

```text
*********
 *******
  *****
   ***
    *
```

### 31. Split star pattern

**Question source** — Basic Q26

Print a solid top row of width 2 × n − 1. Below it, print shrinking sets of stars at both edges. Each new row adds two spaces to the middle, keeping the width constant. The sample uses regular spacing across all rows.

**Source file** — `31_split_star_pattern.c`

```c
#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int star = 0; star < 2 * n - 1; star++) {
        putchar('*');
    }
    puts("");

    for (int width = n - 1; width >= 1; width--) {
        for (int star = 0; star < width; star++) {
            putchar('*');
        }
        for (int space = 0; space < 2 * (n - width) - 1; space++) {
            putchar(' ');
        }
        for (int star = 0; star < width; star++) {
            putchar('*');
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
5
```

**Example output**

```text
*********
**** ****
***   ***
**     **
*       *
```

### 32. Concentric number square

**Question source** — Basic Q27

Use a square of side 2 × n − 1. Each cell has a distance to all four edges. The smallest distance is its ring number, so the printed value is n minus that distance.

**Source file** — `32_concentric_number_square.c`

```c
#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    int size = 2 * n - 1;
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            int ring = row;
            if (col < ring) {
                ring = col;
            }
            if (size - 1 - row < ring) {
                ring = size - 1 - row;
            }
            if (size - 1 - col < ring) {
                ring = size - 1 - col;
            }

            printf("%s%d", col == 0 ? "" : " ", n - ring);
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
4
```

**Example output**

```text
4 4 4 4 4 4 4
4 3 3 3 3 3 4
4 3 2 2 2 3 4
4 3 2 1 2 3 4
4 3 2 2 2 3 4
4 3 3 3 3 3 4
4 4 4 4 4 4 4
```

### 33. Star X with top and bottom borders

**Question source** — Basic Q29

Print a star on the first or last row, on the main diagonal, or on the opposite diagonal. Use spaces in the other cells. For the worksheet size, enter 7.

**Source file** — `33_star_x_with_top_and_bottom_borders.c`

```c
#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int row = 0; row < n; row++) {
        int last = row;
        if (row == 0 || row == n - 1) {
            last = n - 1;
        } else if (n - 1 - row > last) {
            last = n - 1 - row;
        }

        for (int col = 0; col <= last; col++) {
            if (col > 0) {
                putchar(' ');
            }
            if (row == 0 || row == n - 1 || row == col || row + col == n - 1) {
                putchar('*');
            } else {
                putchar(' ');
            }
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
7
```

**Example output**

```text
* * * * * * *
  *       *
    *   *
      *
    *   *
  *       *
* * * * * * *
```

### 34. Odd-sized hooked-cross grid pattern

**Question source** — Company Q38

Enter two equal odd dimensions. Print the whole middle row and column. Follow the worksheet orientation by extending the top arm to the right, the right arm down, the bottom arm to the left and the left arm up.

**Source file** — `34_odd_sized_hooked_cross_grid_pattern.c`

```c
#include <stdio.h>

int main(void)
{
    int rows, columns;

    if (scanf("%d %d", &rows, &columns) != 2 ||
        rows != columns || rows < 1 || rows > 29 || rows % 2 == 0) {
        return 1;
    }

    int last = rows - 1;
    int middle = rows / 2;

    for (int row = 0; row < rows; row++) {
        int end = middle;
        if (row == 0 || row >= middle) {
            end = last;
        }

        for (int col = 0; col <= end; col++) {
            int star = row == middle || col == middle ||
                       (row == 0 && col > middle) ||
                       (col == last && row > middle) ||
                       (row == last && col < middle) ||
                       (col == 0 && row < middle);

            if (col > 0) {
                putchar(' ');
            }
            putchar(star ? '*' : ' ');
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
5 5
```

**Example output**

```text
*   * * *
*   *
* * * * *
    *   *
* * *   *
```

### 35. Square with a number border and letter rings

**Question source** — Company Q63

Every outer cell shows its 1-based row number. For inside cells, the minimum distance to an edge gives the ring: 1 becomes A, 2 becomes B and 3 becomes C.

**Source file** — `35_square_with_a_number_border_and_letter_rings.c`

```c
#include <stdio.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > 54) {
        return 1;
    }

    const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            int ring = row;
            if (col < ring) {
                ring = col;
            }
            if (n - 1 - row < ring) {
                ring = n - 1 - row;
            }
            if (n - 1 - col < ring) {
                ring = n - 1 - col;
            }

            if (col > 0) {
                putchar(' ');
            }
            if (ring == 0) {
                printf("%d", row + 1);
            } else {
                putchar(letters[ring - 1]);
            }
        }
        puts("");
    }
    return 0;
}
```

**Example input**

```text
7
```

**Example output**

```text
1 1 1 1 1 1 1
2 A A A A A 2
3 A B B B A 3
4 A B C B A 4
5 A B B B A 5
6 A A A A A 6
7 7 7 7 7 7 7
```

## Harder array questions

### 36. Super Washing Machines

**Question source** — DSA Q29

If the total is not divisible by n, equal loads are impossible. Subtract the target load from each machine. The running balance tells you how many items must cross the boundary after that machine. A machine with a surplus can send at most one item per move. Take the maximum of each absolute boundary balance and each local surplus. This input expects nonnegative loads.

**Source file** — `36_super_washing_machines.c`

```c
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
```

**Example input**

```text
3
1 0 5
```

**Example output**

```text
3
```

### 37. Sliding-window maximum

**Question source** — DSA Q35

For every start position with room for k elements, scan those k elements and print their maximum. This beginner solution uses two loops and takes O(n × k) time.

**Source file** — `37_sliding_window_maximum.c`

```c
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
```

**Example input**

```text
8
1 3 -1 -3 5 3 6 7
3
```

**Example output**

```text
3 3 5 5 6 7
```

### 38. Magic Index

**Question source** — Cracking the Coding Interview 8.3

An index i is magic when a[i] equals i. This first-pass solution checks every position and works with both distinct values and duplicates. It prints the first matching index, or -1. The book’s sorted-array version also allows faster search techniques.

**Source file** — `38_magic_index.c`

```c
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

    for (int i = 0; i < n; i++) {
        if (a[i] == i) {
            printf("%d\n", i);
            return 0;
        }
    }

    puts("-1");
    return 0;
}
```

**Example input**

```text
5
-10 -5 2 3 7
```

**Example output**

```text
2
```

### 39. Peaks and valleys

**Question source** — Cracking the Coding Interview 10.11

Make the odd indices peaks. For each odd index, find the largest among it and its existing neighbours, then swap the largest into the middle. Even indices form the valleys. Multiple outputs can be valid.

**Source file** — `39_peaks_and_valleys.c`

```c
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
```

**Example input**

```text
5
5 3 1 2 3
```

**Example output**

```text
3 5 1 3 2
```

### 40. Longest subarray with equal letters and numbers

**Question source** — Cracking the Coding Interview 17.5

Enter space-separated letters and integers. Add 1 for a letter and subtract 1 for a number. A repeated running balance means the slice between those positions has equal counts. Store the earliest index for each balance to get the longest slice. The balance lies between −1000 and 1000, so a fixed offset makes it a valid array index.

**Source file** — `40_longest_subarray_with_equal_letters_and_numbers.c`

```c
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
```

**Example input**

```text
7
A 10 B 7 8 C D
```

**Example output**

```text
A 10 B 7 8 C
```
