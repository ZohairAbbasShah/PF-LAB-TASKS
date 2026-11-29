#include<stdio.h>
#include<string.h>

int longest(char code[][30],int n,int p){

    for(int i=0;i<n;i++){
        if(code[i][p]=='\0'){
            return 0;
        }
    }

    for(int i=1;i<n;i++){
        if(code[0][p]!=code[i][p]){
            return 0;
        }
    }

    return 1+longest(code,n,p+1);
}

int main(){

    int n;

    do{
        printf("Enter the number of parcels : ");
        scanf("%i",&n);

        if(n>20 || n<1){
            printf("Enter between 1 and 20 parcels\n");
        }
    }
    while(n>20 || n<1);

    getchar();

    char codes[n][30];

    for(int i=0;i<n;i++){
        printf("Enter tracking code %d: ",i+1);
        fgets(codes[i],30,stdin);
        codes[i][strcspn(codes[i],"\n")]='\0';
    }

    int length=longest(codes,n,0);

    printf("Longest Common Prefix: ");

    for(int i=0;i<length;i++){
        printf("%c",codes[0][i]);
    }
    printf

if(length==0){
    printf("\nNO COMMON PREFIX\n");
}
else if(length<3){
    printf("\nMIXED DISPATCH BATCH\n");
}
else{
    printf("\nCOMMON DISPATCH ROUTE\n");
}

int index=0;
int shortest=strlen(codes[0]);
for(int i=1;i<n;i++){
    if(strlen(codes[i])<shortest){
        shortest=strlen(codes[i]);
        index=i;
    }

}

printf("Shortest Tracking Code: %s\n",codes[index]);
printf("Shortest Tracking Code Length: %d\n",shortest);

    return 0;
}