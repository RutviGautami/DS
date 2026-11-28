#include <stdio.h>

int main(void) {
    int totalDays;
    printf("Enter number of days: ");
    if (scanf("%d", &totalDays) != 1) return 1;
    int years = totalDays / 365;
    int weeks = (totalDays % 365) / 7;
    int days = (totalDays % 365) % 7;
    printf("%d days = %d year, %d week and %d days\n", totalDays, years, weeks, days);
    return 0;
}
