#include<stdio.h>
struct Date{
    int day;
    int month;
    int year;
};
struct Medicine{                                   
    int id;
    char Name[50];
    int Quantity;
    int Unit_price;
    struct Date mfg;                               
    struct Date expiry;
};
int main(){
    int n;
    int value=0;
    int totalvalue=0;
    int highest=0;
    int index=-1;                                 
    int soon=0;                                    
    do{
        printf("Enter the no of medicines : ");
        scanf("%i",&n);

        if(n>20 || n<1){
            printf("Enter under 1-20\n");
        }
    }while(n>20 || n<1);

    printf("Enter the details of each Medicine\n");
    printf("--------------------------------------\n");

    struct Medicine m[n];

    for(int i=0;i<n;i++){

        printf("\nEnter Details of Medicines %i\n",i+1);

        printf("Enter the Name : ");
        scanf("%49s",m[i].Name);

        printf("Enter the Medicine ID : ");
        scanf("%i",&m[i].id);

        printf("Enter the quantity : ");
        scanf("%i",&m[i].Quantity);

        printf("Enter the unit price : ");
        scanf("%i",&m[i].Unit_price);

        printf("Enter the manufacturing day : ");   
        scanf("%i",&m[i].mfg.day);
        printf("Enter the manufacturing month : ");
        scanf("%i",&m[i].mfg.month);
        printf("Enter the manufacturing year : ");
        scanf("%i",&m[i].mfg.year);

        printf("Enter the expiry day : ");          
        scanf("%i",&m[i].expiry.day);
        printf("Enter the expiry month : ");
        scanf("%i",&m[i].expiry.month);
        printf("Enter the expiry year : ");
        scanf("%i",&m[i].expiry.year);
        if(m[i].expiry.year<2026 ||
          (m[i].expiry.year==2026 && m[i].expiry.month<12) ||
          (m[i].expiry.year==2026 && m[i].expiry.month==12 && m[i].expiry.day<15)){
            printf("EXPIRED\n");
            value=m[i].Quantity * m[i].Unit_price;
            totalvalue+=value;
            if(value>highest){
                highest=value;
                index=i;
            }
        }
        else if((m[i].expiry.year==2026 && m[i].expiry.month==12 && m[i].expiry.day>=15) ||
                (m[i].expiry.year==2027 && m[i].expiry.month==1 && m[i].expiry.day<=14)){
            printf("EXPIRING SOON\n");
            soon++;
        }
        else{
            printf("SAFE\n");
        }
    }

    if(index==-1){
        printf("\nNO EXPIRED STOCK\n");
    }
    else{
        printf("\nTotal Value of expired stock : %i\n",totalvalue);
        printf("Medicine with the highest expired stock : %s (ID %i)\n",m[index].Name,m[index].id);
    }
    printf("Medicines expiring soon : %i\n",soon);
    return 0;
}