#include <stdio.h>

int main(void) {
    long totalSeconds;
    printf("Enter total seconds: ");
    if (scanf("%ld", &totalSeconds) != 1) return 1;
    long hours = totalSeconds / 3600;
    long minutes = (totalSeconds % 3600) / 60;
    long seconds = totalSeconds % 60;
    printf("%ld:%02ld:%02ld (%ld Hours, %ld Minutes, %ld Seconds)\n",
           hours, minutes, seconds, hours, minutes, seconds);
    return 0;
}
