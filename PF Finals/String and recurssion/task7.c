#include <stdio.h>
#include <string.h>

/* Recursive: walks through the string one character at a time.
   current = length of the streak at this point
   best    = longest streak seen so far */
int longest(char s[], char ch, int pos, int current, int best) {
    if (s[pos] == '\0')                 /* base case: end of string */
        return best;

    if (s[pos] == ch) {
        current++;                      /* streak continues */
        if (current > best)
            best = current;
    } else {
        current = 0;                    /* streak broken */
    }
    return longest(s, ch, pos + 1, current, best);
}

int main() {
    int n, d;

    do {
        printf("Enter the number of students (1-20): ");
        scanf("%d", &n);
        if (n < 1 || n > 20)
            printf("Enter a value between 1 and 20\n");
    } while (n < 1 || n > 20);

    do {
        printf("Enter the number of working days (1-30): ");
        scanf("%d", &d);
        if (d < 1 || d > 30)
            printf("Enter a value between 1 and 30\n");
    } while (d < 1 || d > 30);

    char att[20][31];                   /* 30 characters + '\0' */

    for (int i = 0; i < n; i++) {
        do {
            printf("Student %d attendance (%d characters): ", i + 1, d);
            scanf("%30s", att[i]);
            if ((int)strlen(att[i]) != d)
                printf("The string must contain exactly %d characters\n", d);
        } while ((int)strlen(att[i]) != d);
    }

    printf("\n");
    for (int i = 0; i < n; i++) {
        int present = 0;
        for (int j = 0; j < d; j++) {
            if (att[i][j] == 'P')
                present++;
        }

        float percent = present * 100.0f / d;
        int longestP = longest(att[i], 'P', 0, 0, 0);
        int longestA = longest(att[i], 'A', 0, 0, 0);

        printf("Student %d:\n", i + 1);
        printf("Attendance: %.1f%%\n", percent);
        printf("Longest Present Streak: %d\n", longestP);
        printf("Longest Absent Streak: %d\n", longestA);

        if (present * 100 >= 75 * d && longestA < 3)
            printf("Status: ELIGIBLE\n\n");
        else
            printf("Status: NOT ELIGIBLE\n\n");
    }

    return 0;
}