#include <stdio.h>

struct FoodItem {
    char name[50];
    int quantity;
    float price;
};

struct Order {
    int id;
    char customer[50];
    struct FoodItem item[3];
};

int main() {
    int n;
    do {
        printf("Enter the number of orders (1-20): ");
        scanf("%d", &n);
        if (n < 1 || n > 20)
            printf("Enter a value between 1 and 20\n");
    } while (n < 1 || n > 20);

    struct Order o[20];
    float subtotal[20], service[20], discount[20], finalBill[20];

    for (int i = 0; i < n; i++) {
        printf("\nOrder %d\n", i + 1);
        printf("Order ID: ");
        scanf("%d", &o[i].id);
        printf("Customer name: ");
        scanf(" %49[^\n]", o[i].customer);

        for (int j = 0; j < 3; j++) {
            printf("  Item %d name: ", j + 1);
            scanf(" %49[^\n]", o[i].item[j].name);
            printf("  Item %d quantity: ", j + 1);
            scanf("%d", &o[i].item[j].quantity);
            printf("  Item %d unit price: ", j + 1);
            scanf("%f", &o[i].item[j].price);
        }
    }

    /* calculations */
    for (int i = 0; i < n; i++) {
        subtotal[i] = 0;
        for (int j = 0; j < 3; j++)
            subtotal[i] += o[i].item[j].quantity * o[i].item[j].price;

        service[i] = subtotal[i] * 0.05f;                    
        discount[i] = (subtotal[i] > 5000) ? subtotal[i] * 0.10f : 0;
        finalBill[i] = subtotal[i] + service[i] - discount[i];
    }

    /* receipts and totals */
    float revenue = 0, totalDiscount = 0;
    int best = 0;

    for (int i = 0; i < n; i++) {
        printf("\n========== RECEIPT ==========\n");
        printf("Order ID: %d\nCustomer: %s\n", o[i].id, o[i].customer);
        printf("-----------------------------\n");
        for (int j = 0; j < 3; j++) {
            printf("%-15s %d x %.2f = %.2f\n",
                   o[i].item[j].name, o[i].item[j].quantity, o[i].item[j].price,
                   o[i].item[j].quantity * o[i].item[j].price);
        }
        printf("-----------------------------\n");
        printf("Subtotal:       %.2f\n", subtotal[i]);
        printf("Service (5%%):   %.2f\n", service[i]);
        printf("Discount:       %.2f\n", discount[i]);
        printf("Final Bill:     %.2f\n", finalBill[i]);

        revenue += finalBill[i];
        totalDiscount += discount[i];
        if (finalBill[i] > finalBill[best])
            best = i;
    }

    printf("\nHighest final bill: Order %d (%s) - %.2f\n",
           o[best].id, o[best].customer, finalBill[best]);
    printf("Total restaurant revenue: %.2f\n", revenue);
    printf("Total discounts given: %.2f\n", totalDiscount);

    return 0;
}