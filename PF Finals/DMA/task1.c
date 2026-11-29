#include<stdio.h>
#include<stdlib.h>

int main(){
    int n;
    double total=0;
    double discount=0;
    double finalamount=0;
    double discountedamount;
    int removeindex;
    double largest=0;
    int index=0;

    printf("Enter the number of item : ");
    scanf("%i",&n);

    double *items=calloc(n,sizeof(double));

    if(items==NULL){
        printf("Memory allocation failed");
        return 0;
    }

    for(int i=0;i<n;i++){
        printf("Enter the price of item %i : ",i+1);
        scanf("%lf",(items+i));

        if(largest<*(items+i)){
            largest=*(items+i);
            index=i;
        }
    }

    for(int i=0;i<n;i++){
        total+=*(items+i);
        discount=0;

        if(*(items+i)>2000){
            discount=(*(items+i))*0.15;
            discountedamount=*(items+i)-discount;

            printf("Item %i Discount : %.2lf\n",i+1,discount);
            printf("Item %i after discount : %.2lf\n",i+1,discountedamount);
        }

        finalamount+=*(items+i)-discount;
    }

    printf("Total Amount : %.2lf\n",total);
    printf("Final Payable : %.2lf\n",finalamount);
    printf("The Most expensive item is item %i with price %.2lf\n",index+1,largest);

    if(n==1){
        printf("Cannot remove item from cart");
        free(items);
        return 0;
    }

    printf("Enter the item position to remove : ");
    scanf("%i",&removeindex);

    removeindex--;

    for(int i=removeindex;i<n-1;i++){
        *(items+i)=*(items+i+1);
    }

    double *tempp=realloc(items,(n-1)*sizeof(double));

    if(tempp==NULL){
        printf("Memory reallocation failed");
        free(items);
        return 0;
    }

    items=tempp;
    n--;

    total=0;
    discount=0;
    finalamount=0;
    largest=0;
    index=0;

    for(int i=0;i<n;i++){
        total+=*(items+i);
        discount=0;

        if(*(items+i)>2000){
            discount=(*(items+i))*0.15;
            discountedamount=*(items+i)-discount;

            printf("Item %i Discount : %.2lf\n",i+1,discount);
            printf("Item %i after discount : %.2lf\n",i+1,discountedamount);
        }

        finalamount+=*(items+i)-discount;

        if(largest<*(items+i)){
            largest=*(items+i);
            index=i;
        }
    }

    printf("Total Amount after removal : %.2lf\n",total);
    printf("Final Payable after removal : %.2lf\n",finalamount);
    printf("The Most expensive item is item %i with price %.2lf\n",index+1,largest);

    free(items);

    return 0;
}
