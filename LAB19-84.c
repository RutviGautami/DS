#include <stdio.h>

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) return 1;

    while (t--) {
        int n;
        if (scanf("%d", &n) != 1 || n <= 0) return 1;

        long long w0;
        if (scanf("%lld", &w0) != 1) return 1;
        long long baseDiff = w0 - 1; // W[1] - 1

        int allEqual = 1;
        for (int i = 2; i <= n; i++) {
            long long wi;
            if (scanf("%lld", &wi) != 1) return 1;
            if (wi - i != baseDiff) {
                allEqual = 0;
            }
        }

        // Edge (i, j) exists iff j - i != W[j] - W[i], i.e. W[i] - i != W[j] - j.
        // If all W[i] - i are identical, no edges exist (n isolated components).
        // Otherwise at least two distinct groups exist, connecting the entire graph (1 component).
        printf("%d\n", allEqual ? n : 1);
    }
    return 0;
}
