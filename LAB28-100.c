#include <stdio.h>

int longestSubarrayAtMostK(const int arr[], int n, int k) {
    int start = 0, maxLen = 0;
    long long currentSum = 0;

    for (int end = 0; end < n; end++) {
        currentSum += arr[end];
        while (currentSum > k && start <= end) {
            currentSum -= arr[start++];
        }
        int windowLen = end - start + 1;
        if (windowLen > maxLen) {
            maxLen = windowLen;
        }
    }
    return maxLen;
}

int main(void) {
    int arr[] = {1, 2, 1, 0, 1, 1, 0};
    int n = sizeof(arr) / sizeof(arr[0]);
    int k = 4;

    int ans = longestSubarrayAtMostK(arr, n, k);
    printf("Longest subarray length with sum <= %d: %d\n", k, ans);
    return 0;
}
