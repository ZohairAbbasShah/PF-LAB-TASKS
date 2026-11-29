
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

int main(){
    int n;
    printf("Enter the total number of recorded days : ");
    scanf("%i",&n);

    float *ptr=malloc(n*sizeof(float));

    if(ptr==NULL){
        printf("Allocation Failed");
        return 0;
    }

    printf("Enter the temperatures\n");
    for(int i=0;i<n;i++){
        scanf("%f",ptr+i);
    }

    float highest=*(ptr+0);
    float lowest=*(ptr+0);

    for(int i=1;i<n;i++){
        if(*(ptr+i)>highest){
            highest=*(ptr+i);
        }
        if(*(ptr+i)<lowest){
            lowest=*(ptr+i);
        }
    }

    printf("Highest temperature : %.2f\n",highest);
    printf("Lowest temperature : %.2f\n",lowest);

    printf("Difference exceeding 8 degrees\n");

    for(int i=0;i<n-1;i++){
        if(fabsf(*(ptr+i+1)-*(ptr+i))>8){
            printf("Day %i - %i\n",i+1,i+2);
            printf("Temperature Difference: %.2f\n",
                   fabsf(*(ptr+i+1)-*(ptr+i)));
        }
    }

    float *temp=realloc(ptr,(n+1)*sizeof(float));

    if(temp==NULL){
        printf("Allocation Failed");
        free(ptr);
        return 0;
    }

    ptr=temp;

    printf("Enter the additional day's temperature: ");
    scanf("%f",ptr+n);

    if(fabsf(*(ptr+n)-*(ptr+n-1))>8){
        printf("Sudden temperature change detected!\n");
        printf("Temperature Difference: %.2f\n",
               fabsf(*(ptr+n)-*(ptr+n-1)));
    }
    else{
        printf("No sudden temperature change.\n");
    }

    highest=*(ptr+0);
    lowest=*(ptr+0);
    float sum=0;

    for(int i=0;i<n+1;i++){
        if(*(ptr+i)>highest){
            highest=*(ptr+i);
        }
        if(*(ptr+i)<lowest){
            lowest=*(ptr+i);
        }
        sum+=*(ptr+i);
    }

    printf("\nUpdated Report\n");
    printf("Highest temperature : %.2f\n",highest);
    printf("Lowest temperature : %.2f\n",lowest);
    printf("Updated Average : %.2f\n",sum/(n+1));

    free(ptr);

    return 0;
}
