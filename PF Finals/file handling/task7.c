#include <stdio.h>
#include <string.h>

int main() {
    FILE *in = fopen("bookings.txt", "r");
    if (in == NULL) {
        printf("Cannot open bookings.txt\n");
        return 1;
    }
    FILE *archive = fopen("cancelled_archive.txt", "a");   /* append: keeps old records */
    FILE *temp = fopen("temp.txt", "w");
    if (archive == NULL || temp == NULL) {
        printf("Cannot open archive or temporary file\n");
        return 1;
    }

    int id, total = 0, cancelled = 0, active = 0;
    char from[50], to[50], status[20];

    while (fscanf(in, "%d %49s %49s %19s", &id, from, to, status) == 4) {
        total++;
        if (strcmp(status, "CANCELLED") == 0) {
            fprintf(archive, "%d %s %s %s\n", id, from, to, status);
            cancelled++;
        } else {
            fprintf(temp, "%d %s %s %s\n", id, from, to, status);
            active++;
        }
    }

    fclose(in);
    fclose(archive);
    fclose(temp);

    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");

    printf("Total bookings processed: %d\n", total);
    printf("Cancelled reservations transferred: %d\n", cancelled);
    printf("Remaining active bookings: %d\n", active);

    return 0;
}