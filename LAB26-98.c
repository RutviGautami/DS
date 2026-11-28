#include <stdio.h>

// Dutch National Flag in-place sort for values 0, 1, 2
void sortColors(int nums[], int n) {
    int low = 0, mid = 0, high = n - 1;
    while (mid <= high) {
        if (nums[mid] == 0) {
            int tmp = nums[low];
            nums[low] = nums[mid];
            nums[mid] = tmp;
            low++;
            mid++;
        } else if (nums[mid] == 1) {
            mid++;
        } else {
            int tmp = nums[mid];
            nums[mid] = nums[high];
            nums[high] = tmp;
            high--;
        }
    }
}

int main(void) {
    int sample[] = {2, 0, 2, 1, 1, 0};
    int n = sizeof(sample) / sizeof(sample[0]);

    sortColors(sample, n);

    printf("Sorted colors: [");
    for (int i = 0; i < n; i++) {
        printf("%d%s", sample[i], (i + 1 < n) ? "," : "");
    }
    printf("]\n");
    return 0;
}
