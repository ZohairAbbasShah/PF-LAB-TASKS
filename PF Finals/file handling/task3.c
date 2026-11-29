#include<stdio.h>
int main(){
    int theorytotal=50;
    int labtotal=25;
    int roll1,theory;
    int roll2,lab;
    int total[4];
    int i=0;
    int failed=0;
    int passed=0;
    int highest=0;
    int highestroll;
    int index;
    FILE *ptr1,*ptr2,*ptr3;
    ptr1=fopen("theory.txt","r");
    ptr2=fopen("lab.txt","r");
    printf("%-10s %-10s %s","Roll No","Thoery","Lab\n");
    printf("----------------------------------\n");
    while((fscanf(ptr1,"%i %i",&roll1,&theory)==2)&& (fscanf(ptr2,"%i %i",&roll2,&lab)==2 )){
        if(roll1==roll2){
            printf("%-10i %-10i %-10i\n",roll1,theory,lab);
            total[i]=theory+lab;
            i++;
        }
    }
    rewind(ptr1);
    rewind(ptr2);
    int j=0;
    ptr3=fopen("final_result.txt","w");
      while((fscanf(ptr1,"%i %i",&roll1,&theory)==2)&& (fscanf(ptr2,"%i %i",&roll2,&lab)==2 )){
        fprintf(ptr3,"%i %i %i %i ",roll1,theory,lab,total[j]);
        if(total[j]>=40 && lab>=10 && theory>=20){
            fputs("Pass\n",ptr3);
            passed++;
        }
        else{
            fputs("Fail\n",ptr3);
            failed++;
        }
        if(highest<total[j]){
            highest=total[j];
            index=j;
            highestroll=roll1;
        }
        j++;
    }
    printf("Total passed student : %d\n",passed);
    printf("Total Failed student : %d\n",failed);
    printf("Highest Combined Marks: %d\n",highest);
    printf("Roll Number: %d\n",highestroll);
   return 0;
}