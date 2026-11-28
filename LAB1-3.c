#include <stdio.h>
#include <ctype.h>

int main(void) {
    char ch;
    printf("Enter a character: ");
    if (scanf(" %c", &ch) != 1) return 1;
    char lower = (char)tolower((unsigned char)ch);
    if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u') {
        printf("'%c' is a Vowel\n", ch);
    } else {
        printf("'%c' is NOT a Vowel\n", ch);
    }
    return 0;
}
