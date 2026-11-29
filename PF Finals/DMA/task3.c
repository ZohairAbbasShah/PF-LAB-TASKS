
#include<stdio.h>
#include<stdlib.h>
int main(){
    int n;
    int highest=0;
    int attempts=0;
    int sus=0;
    int employee=1;
    printf("Enter the total no of employees : ");
    scanf("%d",&n);
    int *emp=malloc(n*sizeof(int));
    if(emp==NULL){
        printf("Memory allocation failed");
        return 1;
    }
    for(int i=0;i<n;i++){
        printf("Employee %i failed count : ",i+1);
        scanf("%i",emp+i);
    }
    for(int i=0;i<n;i++){
        if(*(emp+i)>5){
            printf("Employee %i failed exceed : %i\n",i+1,*(emp+i));
            sus++;
        }
        attempts+=*(emp+i);
        if(*(emp+i)>highest){
            highest=*(emp+i);
            employee=i+1;
        }
    }
    printf("total attempts : %i\n",attempts);
    printf("highest attempted : %i\n",highest);
    printf("Employee with highest attempts : %i\n",employee);

    int j=0;
    if(sus>0){
    int *list=malloc(sus*sizeof(int));
    if(list==NULL){
        printf("Memory allocation failed");
        free(emp);
        return 1;
    }
    for(int i=0;i<n;i++){
        if(*(emp+i)>5){
            *(list+j)=i+1;
            j++;
        }
    }
    for(int i=0;i<sus;i++){
        printf("Suspicious employee number : %i\n",*(list+i));
    }
    free(list);
}
else{
    printf("No suspicious employees found");
}

    free(emp);
    return 0;
}
