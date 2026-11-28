#include <stdio.h>
#include <string.h>

int main(void) {
    int n;
    printf("Enter number of names: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 100) return 1;

    char names[100][100];
    printf("Enter %d names:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%99s", names[i]);
    }

    char temp[100];
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(names[i], names[j]) > 0) {
                strcpy(temp, names[i]);
                strcpy(names[i], names[j]);
                strcpy(names[j], temp);
            }
        }
    }

    printf("Names in alphabetical order:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\n", names[i]);
    }
    return 0;
}
