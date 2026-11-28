#include <stdio.h>
#include <stdlib.h>

static int isVowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

static void reversePrefix(char *s, int len) {
    int l = 0, r = len - 1;
    while (l < r) {
        char tmp = s[l];
        s[l] = s[r];
        s[r] = tmp;
        l++;
        r--;
    }
}

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) return 1;

    while (t--) {
        int n;
        if (scanf("%d", &n) != 1) return 1;
        char *s = (char *)malloc((size_t)(n + 1));
        if (!s) return 1;
        scanf("%s", s);

        for (int i = 0; i < n; i++) {
            if (isVowel(s[i])) {
                reversePrefix(s, i);
            }
        }
        printf("%s\n", s);
        free(s);
    }
    return 0;
}
