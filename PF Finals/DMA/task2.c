#include<stdio.h>
#include<stdlib.h>
void sort(int *ptr,int n){
    for(int i=0;i<n;i++){
        for(int j=0;j<n-i-1;j++){
            if(*(ptr+j)<*(ptr+j+1)){
                int temp=*(ptr+j+1);
                *(ptr+j+1)=*(ptr+j);
                *(ptr+j)=temp;
            }
        }
    }
}
int main(){
    int above=0;
    int sum=0;
    int n;
    printf("Enter the no of student : ");
    scanf("%d",&n);
    int *scores=malloc(n*sizeof(int));
    if(scores==NULL){
        printf("Memory allocation failed");
        return 1;
    }
    for(int i=0;i<n;i++){
        do{
        printf("Enter the student %i marks out of 100: ",i+1);
        scanf("%d",scores+i);
        if(*(scores+i)>100 || *(scores+i)<0){
            printf("Score must be between 0-100\n");
        }
        }while(*(scores+i)>100 || *(scores+i)<0);
    }

    sort(scores,n);

    printf("\n--------------------\n");
    printf("Scores\n");
    for(int i=0;i<n;i++){
        printf("%i\n",*(scores+i));
        sum+=*(scores+i);
        if(*(scores+i)>=70){
            above++;
        }
    }
    float avg=(float)sum/n;
    printf("Average scores : %.2f\n",avg);
    printf("ABove 70 students: %i\n",above);

    int additional;
    printf("Enter the no of student additional added : ");
    scanf("%i",&additional);
    int *temp=realloc(scores,(n+additional)*sizeof(int));
    if(temp==NULL){
        printf("Memory reallocation failed");
        free(scores);
        return 1;
    }
    scores=temp;

    for(int i=n;i<n+additional;i++){
        do{
        printf("Enter the student %i marks out of 100: ",i+1);
        scanf("%d",scores+i);
        if(*(scores+i)>100 || *(scores+i)<0){
            printf("Score must be between 0-100\n");
        }
        }while(*(scores+i)>100 || *(scores+i)<0);
    }

    above=0;
    sum=0;
    sort(scores,n+additional);
    printf("\n--------------------\n");
    printf("Scores\n");
    for(int i=0;i<n+additional;i++){
        printf("%i\n",*(scores+i));
        sum+=*(scores+i);
        if(*(scores+i)>=70){
            above++;
        }
    }
    avg=(float)sum/(n+additional);
    printf("Average scores : %.2f\n",avg);
    printf("Above 70 students: %i\n",above);
    free(scores);
   return 0;
}