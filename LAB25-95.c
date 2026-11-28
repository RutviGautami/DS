#include <stdio.h>
#include <stdlib.h>

void countingSort(int arr[], int n) {
    if (n <= 0) return;
    int maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) maxVal = arr[i];
    }

    int *count = (int *)calloc((size_t)(maxVal + 1), sizeof(int));
    int *output = (int *)malloc((size_t)n * sizeof(int));
    if (!count || !output) {
        free(count);
        free(output);
        return;
    }

    for (int i = 0; i < n; i++) count[arr[i]]++;
    for (int i = 1; i <= maxVal; i++) count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }
    for (int i = 0; i < n; i++) arr[i] = output[i];

    free(count);
    free(output);
}

int main(void) {
    int n;
    printf("Enter number of non-negative elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 200) return 1;

    int arr[200];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    countingSort(arr, n);

    printf("Sorted array (Counting Sort): ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    return 0;
}
