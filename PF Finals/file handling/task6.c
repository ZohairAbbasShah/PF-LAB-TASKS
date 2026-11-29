#include <stdio.h>
#include <string.h>

int main() {
    FILE *in = fopen("login_logs.txt", "r");
    if (in == NULL) {
        printf("Cannot open login_logs.txt\n");
        return 1;
    }

    char names[50][30];
    int fails[50];
    int users = 0, totalSuccess = 0, totalFail = 0;
    char name[30], status[20];

    while (fscanf(in, "%29s %19s", name, status) == 2) {
        int idx = -1;
        for (int i = 0; i < users; i++) {
            if (strcmp(names[i], name) == 0) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            idx = users++;
            strcpy(names[idx], name);
            fails[idx] = 0;
        }

        if (strcmp(status, "FAIL") == 0) {
            fails[idx]++;
            totalFail++;
        } else {
            totalSuccess++;
        }
    }
    fclose(in);

    FILE *out = fopen("suspicious_users.txt", "w");
    if (out == NULL) {
        printf("Cannot create suspicious_users.txt\n");
        return 1;
    }

    int highest = 0, highestIdx = -1;
    for (int i = 0; i < users; i++) {
        if (fails[i] >= 3)
            fprintf(out, "%s %d\n", names[i], fails[i]);
        if (fails[i] > highest) {         
            highest = fails[i];
            highestIdx = i;
        }
    }
    fclose(out);

    printf("Successful logins: %d\n", totalSuccess);
    printf("Failed logins: %d\n", totalFail);
    printf("Unique users: %d\n", users);
    if (highestIdx != -1)
        printf("Most failed attempts: %s (%d)\n", names[highestIdx], highest);
    else
        printf("No failed attempts\n");

    return 0;
}