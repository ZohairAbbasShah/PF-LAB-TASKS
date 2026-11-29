
#include<stdio.h>
#include<stdlib.h>

int main(){
    int n;

    printf("Enter the total no of storage compartment: ");
    scanf("%i",&n);

    int *ptr=malloc(n*sizeof(int));

    if(ptr==NULL){
        printf("Memory allocation failed");
        return 1;
    }

    printf("Enter the stock Quantity:\n");

    for(int i=0;i<n;i++){
        scanf("%i",(ptr+i));
    }

    int j=0;
    int *temp=malloc(n*sizeof(int));

    if(temp==NULL){
        printf("Memory allocation failed");
        free(ptr);
        return 1;
    }

    int removed=0;

    for(int i=0;i<n;i++){
        if(*(ptr+i)!=0){
            *(temp+j)=*(ptr+i);
            j++;
        }
        else{
            removed++;
        }
    }

    int newsize=j;

    if(newsize>0){
        int *newptr=realloc(ptr,newsize*sizeof(int));

        if(newptr==NULL){
            printf("Memory reallocation failed");
            free(ptr);
            free(temp);
            return 1;
        }

        ptr=newptr;

        for(int i=0;i<j;i++){
            *(ptr+i)=*(temp+i);
        }
    }
    else{
        free(ptr);
        ptr=NULL;
    }

    printf("\nUpdated Stock Quantities:\n");

    int remainingstock=0;

    for(int i=0;i<newsize;i++){
        printf("%i ",*(ptr+i));
        remainingstock+=*(ptr+i);
    }

    printf("\nTotal no of removed components: %i\n",removed);
    printf("Total Remaining Stock: %i\n",remainingstock);

    if(remainingstock==0){
        printf("Warehouse Empty");
    }
    free(ptr);
    free(temp);
    return 0;
}
