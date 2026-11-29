#include<stdio.h>
#include<string.h>
#include<ctype.h>

char removenonalpha(char code[],char newcode[],int pos,int outpos){
    if(code[pos]=='\0'){
        newcode[outpos]='\0';
    }
    if(isalnum((unsigned char)code[pos])){
       newcode[outpos]=toupper((unsigned char) code[i]);
        return (code,newcode,pos+1,outpos+1);
    }
     return (code,newcode,pos+1,outpos);

}
int main(){
     int n;
     int duplicte=0;
     int valid=0;
     do{
     printf("Enter the number of ticket codes :");
     scanf("%i",&n);
     if(n>20 || n<1){
        printf("Enter under 1-20");
     }
     }
     while(n>20 || n<1);
     getchar();
     char codes[n][60];
     char newcode[n][60];

     for(int i=0;i<n;i++){
     printf("Enter the code : ");
     fgets(codes[i],60,stdin);
     codes[i][strcspn(codes[i],"\n")]='\0';
     }
     for(int i=0;i<n;i++){
        removenonalpha(codes[i],newcode,0,0);
     }
    printf("Orignal codes : ");
    for(int i=0;i<n;i++){
        if(strlen(newcode[i])==0){         
            printf("%s -> INVALID TICKET\n",codes[i]);
            continue;
        }
        printf("%s\n",codes[i]);
        valid++;
        printf("%s\n",newcode[i]);
        for(int j=0;j<i;j++){
        if(strcmp(newcode[i],newcode[j])==0){
            duplicte++;
            break;
        }
    }
 }
    printf("Uniques Valid Tickets : %i",n-duplicte);
    printf("Duplicate Enteries : %i",duplicte);
    
   return 0;
}