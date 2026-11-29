#include <stdio.h>
#include <stdlib.h>

int packagesFor(int members) {
    if (members <= 3) return 2;
    if (members <= 6) return 4;
    return 6;
}

int main() {
    int n;
    printf("Enter the number of registered families: ");
    scanf("%d", &n);
    if (n < 1) {
        printf("Invalid number of families\n");
        return 1;
    }

    int *members = (int *)malloc(n * sizeof(int));
    int *packages = (int *)malloc(n * sizeof(int));
    if (members == NULL || packages == NULL) {
        printf("Memory allocation failed\n");
        free(members);
        free(packages);
        return 1;
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        printf("Enter members in family %d: ", i + 1);
        scanf("%d", members + i);
        *(packages + i) = packagesFor(*(members + i));
        total += *(packages + i);
    }
    printf("\nTotal required packages: %d\n", total);

    int extra;
    printf("\nHow many new families have registered? ");
    scanf("%d", &extra);

    if (extra > 0) {
        int *tempM = (int *)realloc(members, (n + extra) * sizeof(int));
        if (tempM == NULL) {
            printf("Memory reallocation failed\n");
            free(members);
            free(packages);
            return 1;
        }
        members = tempM;

        int *tempP = (int *)realloc(packages, (n + extra) * sizeof(int));
        if (tempP == NULL) {
            printf("Memory reallocation failed\n");
            free(members);
            free(packages);
            return 1;
        }
        packages = tempP;

        for (int i = n; i < n + extra; i++) {
            printf("Enter members in new family %d: ", i - n + 1);
            scanf("%d", members + i);
            *(packages + i) = packagesFor(*(members + i));
            total += *(packages + i);
        }
        n += extra;
    }

    printf("\nUpdated total required packages: %d\n", total);

    free(members);
    free(packages);
    return 0;
}