#include<stdio.h>
struct Patients{
   int id;
   char name[30];
   int priority;
   int time;
};
int main(){
   FILE *fptr,*fptr2;
   int patientcounter=0;
   int urgentcounter=0;
   int Waitingtime=0;
   fptr=fopen("patients.txt","r");
      if(fptr==NULL){
      printf("File not found");
      return 0;
   }
   fptr2=fopen("urgentcases.txt","w");
   struct Patients s;
   printf("%-20s %-20s %-15s %-10s","Patients Id","Patients Name","Priority","Waiting Time\n");
   printf("-------------------------------------------------------------------------------\n");
   while((fscanf(fptr,"%i %s %i %i",&s.id,s.name,&s.priority,&s.time))==4){
      printf("%-20i %-20s %-15i %-10i\n",s.id,s.name,s.priority,s.time);
      if(s.priority==1 || s.time>60){
         fprintf(fptr2,"%i %s %i %i\n",s.id,s.name,s.priority,s.time);
         urgentcounter++;
      }
      patientcounter++;
      Waitingtime+=s.time;
   }
   fclose(fptr);
   fclose(fptr2);
   float average=Waitingtime/patientcounter;
   printf("\n=====Final Report====\n");
   printf("Total Patients : %i\n",patientcounter);
   printf("Total Urgent Patients : %i\n",urgentcounter);
   printf("Average Waiting time: %.2f\n",average);

   
   return 0;
}