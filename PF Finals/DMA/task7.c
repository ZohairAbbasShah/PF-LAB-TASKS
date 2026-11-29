#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    printf("Enter the number of completed rides: ");
    scanf("%d", &n);
    if (n < 1) {
        printf("Invalid number of rides\n");
        return 1;
    }

    float *fare = (float *)malloc(n * sizeof(float));
    float *earn = (float *)malloc(n * sizeof(float));
    if (fare == NULL || earn == NULL) {
        printf("Memory allocation failed\n");
        free(fare);
        free(earn);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter fare of ride %d: ", i + 1);
        scanf("%f", fare + i);
    }

    float totalCommission = 0, totalEarnings = 0;
    int bestRide = 0;

    for (int i = 0; i < n; i++) {
        float commission = *(fare + i) * 0.10f;
        *(earn + i) = *(fare + i) - commission;

        totalCommission += commission;
        totalEarnings += *(earn + i);

        if (*(earn + i) > *(earn + bestRide))
            bestRide = i;
    }

    printf("\nTotal company commission: %.2f\n", totalCommission);
    printf("Total driver earnings: %.2f\n", totalEarnings);
    printf("Highest earning ride: Ride %d (%.2f)\n", bestRide + 1, *(earn + bestRide));

    float threshold;
    printf("\nEnter minimum earning threshold: ");
    scanf("%f", &threshold);

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (*(earn + i) >= threshold)
            count++;
    }

    if (count == 0) {
        printf("NO QUALIFYING RIDES\n");       
    } else {
        float *selected = (float *)malloc(count * sizeof(float));
        if (selected == NULL) {
            printf("Memory allocation failed\n");
            free(fare);
            free(earn);
            return 1;
        }

        int k = 0;
        for (int i = 0; i < n; i++) {
            if (*(earn + i) >= threshold) {
                *(selected + k) = *(earn + i);
                k++;
            }
        }

        printf("Rides meeting the threshold: %d\n", count);
        for (int i = 0; i < count; i++)
            printf("%.2f\n", *(selected + i));

        free(selected);
    }

    free(fare);
    free(earn);
    return 0;
}