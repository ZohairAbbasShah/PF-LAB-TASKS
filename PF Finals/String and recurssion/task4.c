#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<String.h>
int findmotif(char DNA[],char motif[],int pos){
    if(DNA[pos]=='\0'){
        return 0;
    }
    if(strncmp(&DNA[pos],motif,strlen(motif))==0){
        return 1 + findmotif(DNA,motif,pos+1);
    }
    return findmotif(DNA,motif,pos+1);

}
int uppercase(char DNA[],int n){
    for(int i=0;i<n;i++){
        DNA[i]=toupper((unsigned char) DNA[i]);
    }
}
int main(){
    int n;
    int occurance;
    int highest=0;
    int index;
    int zero=0;
    do{
    printf("Enter the no of DNA Sequence");
    scanf("%i",&n);
    if(n>10 || n<1){
        printf("Must be between 1-10");
    }
}
    while(n>10 || n<1);
    getchar();
    int size;
    char DNA[n][100];
    char motif[20];
    for(int i=0;i<n;i++){
        printf("Enter the DNA : ");
        fgets(DNA[i],100,stdin);
        DNA[n][strcspn(DNA[i],"\n")]='\0';
        size=strlen(DNA[i]);
        uppercase(DNA[i],size);
    }
    printf("Enter the motif : ");
    scanf("%s",motif);
    for(int i=0;i<n;i++){
        occurance=findmotif(DNA[i],motif,0);
        printf("Sample %i : %i occurrences\n",i+1,occurance);
        if(occurance>highest){
            highest=occurance;
            index=i+1;
        }
        if(occurance==0){
            zero+=0;
        }
    }
    printf("Highest Occurences : Sample %i\n",index);
    printf("Sample Without Motif : %i",zero);
   return 0;
}