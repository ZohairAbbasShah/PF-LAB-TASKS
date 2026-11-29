#include<stdio.h>
#include<string.h>

int binarysearch(int n,char books[n][50],char search[],int low,int high){
    if(low>high){
        return -1;
    }
    
    int mid;
    mid=low+(high-low)/2;

    if(strcmp(books[mid],search)==0){
        printf("Book Found at index %i",mid+1);
        return 1;
    }

    if(strcmp(books[mid],search)<0){
        return binarysearch(n,books,search,mid+1,high);
    }

    if(strcmp(books[mid],search)>0){
        return binarysearch(n,books,search,low,mid-1);
    }

    return -1;
}

int main(){
    int n;

    do{
        printf("Enter the no of books(max 20) : ");
        scanf("%i",&n);
    }
    while(n>20 || n<1);

    getchar();
    char books[n][50];

    printf("Enter the book names\n");

    for(int i=0;i<n;i++){
        printf("book %i : ",i+1);
        fgets(books[i],50,stdin);
        books[i][strcspn(books[i],"\n")]='\0';
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n-i-1;j++){
            if(strcmp(books[j],books[j+1])>0){
                char temp[50];
                strcpy(temp,books[j]);
                strcpy(books[j],books[j+1]);
                strcpy(books[j+1],temp);
            }
        }
    }

    printf("\nSorted books:\n");

    for(int i=0;i<n;i++){
        printf("%s\n",books[i]);
    }

    char search[50];

    printf("Enter the book to search : ");
    fgets(search,50,stdin);
    search[strcspn(search,"\n")]='\0';

    if(binarysearch(n,books,search,0,n-1)==-1){
        printf("Book not found");
    }

    return 0;
}
