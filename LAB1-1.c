#include <stdio.h>

#define PI 3.141592653589793

int main(void) {
    double r;
    printf("Enter radius of circle: ");
    if (scanf("%lf", &r) != 1) return 1;
    printf("Area of Circle = %.2lf\n", PI * r * r);
    return 0;
}
