
#include<stdio.h>

struct Product{
    int Product_Id;
    char Product_Name[30];
    int Unit_Price;
    int Available_stock;
    int Req_Quantity;
};

struct Order{
    int Customer_ID;
    char Customer_Name[30];
    struct Product p[3];
};

int main(){

    int n;

    do{
        printf("Enter the number of orders : ");
        scanf("%i",&n);

        if(n>10 || n<1){
            printf("Enter between 1 and 10\n");
        }
    }
    while(n>10 || n<1);

    struct Order o[n];

    for(int j=0;j<n;j++){

        printf("\nCustomer %i\n",j+1);

        printf("Customer Id : ");
        scanf("%i",&(o[j].Customer_ID));

        printf("Customer Name : ");
        scanf("%29s",o[j].Customer_Name);

        for(int i=0;i<3;i++){

            printf("\nProduct %i\n",i+1);

            printf("Product ID : ");
            scanf("%i",&(o[j].p[i].Product_Id));

            printf("Product Name : ");
            scanf("%29s",o[j].p[i].Product_Name);

            printf("Unit Price : ");
            scanf("%i",&(o[j].p[i].Unit_Price));

            printf("Available stock : ");
            scanf("%i",&(o[j].p[i].Available_stock));

            printf("Requested Quantity : ");
            scanf("%i",&(o[j].p[i].Req_Quantity));
        }
    }

    int total;
    int Revenue=0;
    int highest=0;
    int highestID=0;

    printf("\nORDER DETAILS\n");
    printf("-------------------------\n");

    for(int i=0;i<n;i++){

        int valid=1;
        total=0;

        for(int j=0;j<3;j++){

            if(o[i].p[j].Req_Quantity > o[i].p[j].Available_stock){
                valid=0;
            }
        }

        printf("\nCustomer ID : %i\n",o[i].Customer_ID);

        if(valid==0){

            printf("Status : REJECTED\n");
            printf("Total : 0\n");
        }

        else{

            for(int j=0;j<3;j++){

                total=total+(o[i].p[j].Unit_Price * o[i].p[j].Req_Quantity);

            }

            if(total>10000){
                total=total-(total*0.10);
            }

            printf("Status : CONFIRMED\n");
            printf("Final Payable Amount : %i\n",total);

            Revenue+=total;

            if(total>highest){
                highest=total;
                highestID=o[i].Customer_ID;
            }
        }
    }

    printf("\nTotal Revenue : %i\n",Revenue);
    printf("Customer ID with Highest Order : %i\n",highestID);
    printf("Highest Order Amount : %i\n",highest);

    return 0;
}
