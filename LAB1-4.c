#include <stdio.h>

int main(void) {
    int a, b, c;
    printf("Enter three numbers: ");
    if (scanf("%d %d %d", &a, &b, &c) != 3) return 1;
    int max = (a >= b && a >= c) ? a : ((b >= c) ? b : c);
    printf("Largest number = %d\n", max);
    return 0;
}
