#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    printf("Enter the number of students: ");
    scanf("%d", &n);
    if (n < 1) {
        printf("Invalid number of students\n");
        return 1;
    }

    int *raw = (int *)malloc(n * sizeof(int));
    float *norm = (float *)malloc(n * sizeof(float));
    if (raw == NULL || norm == NULL) {
        printf("Memory allocation failed\n");
        free(raw);
        free(norm);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter raw score of student %d: ", i + 1);
        scanf("%d", raw + i);                    
    }

    int highest = *raw;
    for (int i = 1; i < n; i++) {
        if (*(raw + i) > highest)
            highest = *(raw + i);
    }

    int passed = 0;
    float sum = 0;

    printf("\nStudent  Raw  Normalized\n");
    for (int i = 0; i < n; i++) {
        if (highest == 0)
            *(norm + i) = 0;                    
        else
            *(norm + i) = (float)*(raw + i) / highest * 100;

        printf("%-8d %-4d %.2f\n", i + 1, *(raw + i), *(norm + i));

        if (*(norm + i) >= 60)
            passed++;
        sum += *(norm + i);
    }

    printf("\nStudents with normalized score >= 60: %d\n", passed);
    printf("Average normalized score: %.2f\n", sum / n);

    free(raw);
    free(norm);
    return 0;
}