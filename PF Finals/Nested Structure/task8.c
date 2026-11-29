#include <stdio.h>

struct Family {
    int id;
    char head[50];
    int members;
};

struct Camp {
    int id;
    char location[50];
    int available;
    int numFamilies;
    struct Family f[5];
};

int packagesFor(int members) {
    if (members <= 3) return 2;
    if (members <= 6) return 4;
    return 6;
}

int main() {
    int n;
    do {
        printf("Enter the number of camps (1-10): ");
        scanf("%d", &n);
        if (n < 1 || n > 10)
            printf("Enter a value between 1 and 10\n");
    } while (n < 1 || n > 10);

    struct Camp c[10];

    for (int i = 0; i < n; i++) {
        printf("\nCamp %d\n", i + 1);
        printf("Camp ID: ");
        scanf("%d", &c[i].id);
        printf("Location: ");
        scanf(" %49[^\n]", c[i].location);
        printf("Available food packages: ");
        scanf("%d", &c[i].available);

        do {
            printf("Number of families (1-5): ");
            scanf("%d", &c[i].numFamilies);
            if (c[i].numFamilies < 1 || c[i].numFamilies > 5)
                printf("A camp holds at most 5 families\n");
        } while (c[i].numFamilies < 1 || c[i].numFamilies > 5);

        for (int j = 0; j < c[i].numFamilies; j++) {
            printf("  Family %d ID: ", j + 1);
            scanf("%d", &c[i].f[j].id);
            printf("  Family %d head name: ", j + 1);
            scanf(" %49[^\n]", c[i].f[j].head);
            printf("  Family %d members: ", j + 1);
            scanf("%d", &c[i].f[j].members);
        }
    }

    int required[10], population[10], shortage[10];
    int totalShortage = 0, worst = -1;

    for (int i = 0; i < n; i++) {
        required[i] = 0;
        population[i] = 0;

        for (int j = 0; j < c[i].numFamilies; j++) {
            required[i] += packagesFor(c[i].f[j].members);
            population[i] += c[i].f[j].members;
        }

        shortage[i] = (required[i] > c[i].available) ? required[i] - c[i].available : 0;
        totalShortage += shortage[i];

        if (shortage[i] > 0 && (worst == -1 || shortage[i] > shortage[worst]))
            worst = i;
    }

    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("Camp %d (%s)\n", c[i].id, c[i].location);
        printf("  Total population: %d\n", population[i]);
        printf("  Required packages: %d\n", required[i]);
        printf("  Available packages: %d\n", c[i].available);
        printf("  Status: %s\n\n", shortage[i] == 0 ? "SUFFICIENT" : "SHORTAGE");
    }

    if (worst == -1) {
        printf("NO SUPPLY SHORTAGE\n");
    } else {
        printf("Highest shortage: Camp %d (%s) - %d packages\n",
               c[worst].id, c[worst].location, shortage[worst]);
        printf("Total additional packages required: %d\n", totalShortage);
    }

    return 0;
}