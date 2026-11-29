#include <stdio.h>

int main() {
    int n;
    printf("How many new orders? ");
    scanf("%d", &n);

    FILE *f = fopen("orders.txt", "a");        /* append: previous orders are kept */
    if (f == NULL) {
        printf("Cannot open orders.txt\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        int id, qty, price;
        char item[50];
        printf("\nOrder %d\n", i + 1);
        printf("Order ID: ");
        scanf("%d", &id);
        printf("Item name: ");
        scanf("%49s", item);
        printf("Quantity: ");
        scanf("%d", &qty);
        printf("Unit price: ");
        scanf("%d", &price);
        fprintf(f, "%d %s %d %d\n", id, item, qty, price);
    }
    fclose(f);

    FILE *in = fopen("orders.txt", "r");
    FILE *out = fopen("daily_sales.txt", "w");
    if (in == NULL || out == NULL) {
        printf("File error\n");
        return 1;
    }

    int id, qty, price;
    char item[50];
    int count = 0, highestId = -1;
    long revenue = 0, highestBill = 0;

    while (fscanf(in, "%d %49s %d %d", &id, item, &qty, &price) == 4) {
        long total = (long)qty * price;
        fprintf(out, "%d %s %ld\n", id, item, total);

        count++;
        revenue += total;
        if (total > highestBill) {
            highestBill = total;
            highestId = id;
        }
    }
    fclose(in);
    fclose(out);

    if (count == 0) {
        printf("No orders found\n");
        return 0;
    }

    printf("\nTotal orders: %d\n", count);
    printf("Total daily revenue: %ld\n", revenue);
    printf("Average order value: %.2f\n", (double)revenue / count);
    printf("Highest bill: Order %d (%ld)\n", highestId, highestBill);

    return 0;
}