#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    int semester;
};

struct Room {
    int roomNo;
    int floor;
    int occupants;
    struct Student s[3];
};

int main() {
    int n;
    do {
        printf("Enter the number of rooms (1-15): ");
        scanf("%d", &n);
        if (n < 1 || n > 15)
            printf("Enter a value between 1 and 15\n");
    } while (n < 1 || n > 15);

    struct Room r[15];

    for (int i = 0; i < n; i++) {
        printf("\nRoom %d\n", i + 1);
        printf("Room number: ");
        scanf("%d", &r[i].roomNo);
        printf("Floor number: ");
        scanf("%d", &r[i].floor);

        do {
            printf("Number of occupants (0-3): ");
            scanf("%d", &r[i].occupants);
            if (r[i].occupants < 0 || r[i].occupants > 3)
                printf("A room holds at most 3 students\n");
        } while (r[i].occupants < 0 || r[i].occupants > 3);

        for (int j = 0; j < r[i].occupants; j++) {
            printf("  Student %d roll number: ", j + 1);
            scanf("%d", &r[i].s[j].roll);
            printf("  Student %d name: ", j + 1);
            scanf(" %49[^\n]", r[i].s[j].name);
            printf("  Student %d semester: ", j + 1);
            scanf("%d", &r[i].s[j].semester);
        }
    }

    /* search by roll number */
    int search, found = 0;
    printf("\nEnter roll number to search: ");
    scanf("%d", &search);

    for (int i = 0; i < n && !found; i++) {
        for (int j = 0; j < r[i].occupants; j++) {
            if (r[i].s[j].roll == search) {
                printf("Roll: %d\nName: %s\nSemester: %d\nRoom: %d\n",
                       r[i].s[j].roll, r[i].s[j].name,
                       r[i].s[j].semester, r[i].roomNo);
                found = 1;
                break;
            }
        }
    }
    if (!found)
        printf("Student not found\n");

    int totalStudents = 0, totalBeds = 0, maxOcc = 0;

    printf("\nRoom  Occupants  Available Beds\n");
    for (int i = 0; i < n; i++) {
        int beds = 3 - r[i].occupants;
        printf("%-5d %-10d %d\n", r[i].roomNo, r[i].occupants, beds);
        totalStudents += r[i].occupants;
        totalBeds += beds;
        if (r[i].occupants > maxOcc)
            maxOcc = r[i].occupants;
    }

    printf("\nHighest occupancy (%d): ", maxOcc);
    for (int i = 0; i < n; i++) {
        if (r[i].occupants == maxOcc)
            printf("Room %d  ", r[i].roomNo);
    }
    printf("\nTotal students: %d\n", totalStudents);
    printf("Total available beds: %d\n", totalBeds);

    return 0;
}