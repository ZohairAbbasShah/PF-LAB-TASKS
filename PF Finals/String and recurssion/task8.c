#include<stdlib.h>
#include<string.h>
#include<stdio.h>

int consecutive(char log[],char ch,int pos){                  
   if(ch!=log[pos]){
      return 0;
   }
   return 1 + consecutive(log,ch,pos+1);
}
int main(){
   int n;
   do{                                                        
      printf("Enter the no of delivery status log :");
      scanf("%i",&n);
      if(n<1 || n>10){
         printf("Enter 1-10\n");
      }
   }while(n<1 || n>10);

   char log[n][81];
   for(int i=0;i<n;i++){
      scanf("%80s",log[i]);
   }
   char Compressed[n][170];                                   
   int reduced=0;
   for(int i=0;i<n;i++){
      Compressed[i][0]='\0';
      int orignal=strlen(log[i]);
      for(int j=0;log[i][j]!='\0';){
         char ch=log[i][j];                                  
         int count=consecutive(log[i],ch,j);                  
         char temp[20];
         sprintf(temp,"%c%i",ch,count);                       
         strcat(Compressed[i],temp);                          
         j+=count;
      }
      printf("Log %d: %s\n",i+1,Compressed[i]);
      int new=strlen(Compressed[i]);
      printf("Orignal Length : %i\n",orignal);
      printf("Compressed Length : %i\n\n",new);
      if(orignal>new){
         reduced++;
      }
   }
   printf("Log with reduced length : %i\n",reduced);
   return 0;
}