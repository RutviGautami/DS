#include <stdio.h>
#include <stdlib.h>

static void countSortByDigit(int arr[], int n, int exp) {
    int *output = (int *)malloc((size_t)n * sizeof(int));
    int count[10] = {0};
    if (!output) return;

    for (int i = 0; i < n; i++) count[(arr[i] / exp) % 10]++;
    for (int i = 1; i < 10; i++) count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }
    for (int i = 0; i < n; i++) arr[i] = output[i];
    free(output);
}

void radixSort(int arr[], int n) {
    if (n <= 0) return;
    int maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) maxVal = arr[i];
    }
    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        countSortByDigit(arr, n, exp);
    }
}

int main(void) {
    int n;
    printf("Enter number of non-negative elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 200) return 1;

    int arr[200];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    radixSort(arr, n);

    printf("Sorted array (Radix Sort): ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    return 0;
}
