
#include<stdio.h>
#include<string.h>

struct room{
    char type[20];
    int dailycharges;
};

struct Patients{
    int PatientsID;
    char Name[30];
    int Age;
    int NoofDays;
    int treatmentCharges;
    struct room r1;
};

int main(){

    int n;

    do{
        printf("Enter the number of patients : ");
        scanf("%i",&n);

        if(n>20 || n<1){
            printf("Enter between 1 and 20 \n");
        }
    }
    while(n>20 || n<1);

    int total[n];
    struct Patients p[n];

    for(int i=0;i<n;i++){

        printf("Patients %i details\n",i+1);
        printf("--------------------------\n");

        printf("Patient Id : ");
        scanf("%i",&(p[i].PatientsID));

        printf("Patient Name : ");
        scanf("%29s",(p[i].Name));

        printf("Patient Age : ");
        scanf("%i",&(p[i].Age));

        printf("No of days : ");
        scanf("%i",&(p[i].NoofDays));

        printf("Patient treatment Charges : ");
        scanf("%i",&(p[i].treatmentCharges));

        printf("Enter the room type : ");
        scanf("%19s",p[i].r1.type);

        if(strcmp(p[i].r1.type,"General")==0){
            p[i].r1.dailycharges=2000;
        }
        else if(strcmp(p[i].r1.type,"Semi-Private")==0){
            p[i].r1.dailycharges=4000;
        }
        else{
            p[i].r1.dailycharges=7000;
        }

        total[i]=(p[i].r1.dailycharges*p[i].NoofDays)+p[i].treatmentCharges;

        if(p[i].Age>=60){
            total[i]=total[i]-(total[i]*0.10);
        }
    }

    int highest=total[0];
    int index=0;
    int totalrevenue=0;

    printf("\nPatients Details\n");
    printf("---------------------------\n");

    for(int i=0;i<n;i++){

        printf("Patient %i\n",i+1);
        printf("Patient ID: %i\n",p[i].PatientsID);
        printf("Patient Name: %s\n",p[i].Name);
        printf("Total Bill: %i\n",total[i]);

        if(total[i]>highest){
            highest=total[i];
            index=i;
        }

        totalrevenue+=total[i];
    }

    printf("\nPatient with Highest Bill: %s\n",p[index].Name);
    printf("Highest Bill: %i\n",highest);
    printf("Total Hospital Revenue: %i\n",totalrevenue);

    return 0;
}
