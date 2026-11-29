
#include<stdio.h>

struct FinancialDetails{
    int monthly_income;
    int monthly_expenses;
    int loan_payment;
};

struct CreditProfile{
    int credit_score;
    int loan_req;
};

struct Applicant{
    char Name[50];
    int ApplicantId;
    struct FinancialDetails f1;
    struct CreditProfile c1;
};

int main(){
    int n;
    int totalLoan=0;
    int index=-1;

    do{
        printf("Enter the no of applicant : ");
        scanf("%i",&n);

        if(n>20 || n<1){
            printf("Enter under 1-20\n");
        }
    }while(n>20 || n<1);

    int DTI[n];
    int highest=0;

    printf("Enter the details of Applicants\n");
    printf("--------------------------------------\n");

    struct Applicant a[n];

    for(int i=0;i<n;i++){

        printf("\nEnter Details of Applicant %i\n",i+1);

        printf("Enter the Name : ");
        scanf("%49s",a[i].Name);

        printf("Enter the Application ID : ");
        scanf("%i",&a[i].ApplicantId);

        printf("Enter the monthly income : ");
        scanf("%i",&a[i].f1.monthly_income);

        printf("Enter the monthly expenses : ");
        scanf("%i",&a[i].f1.monthly_expenses);

        printf("Enter the Existing loan payment : ");
        scanf("%i",&a[i].f1.loan_payment);

        printf("Enter the Credit Score : ");
        scanf("%i",&a[i].c1.credit_score);

        printf("Enter the Requested loan Amount : ");
        scanf("%i",&a[i].c1.loan_req);

        DTI[i] = ((a[i].f1.monthly_expenses +
                   a[i].f1.loan_payment)*100) /
                   a[i].f1.monthly_income;

        printf("----------------------------------\n");

        printf("Application ID : %i\n",a[i].ApplicantId);
        printf("DTI : %i%%\n",DTI[i]);
        printf("Credit Score : %i\n",a[i].c1.credit_score);

        if(DTI[i]<=40 &&
           a[i].f1.monthly_income>=50000 &&
           a[i].c1.credit_score>=650){

            printf("Eligible\n");

            totalLoan+=a[i].c1.loan_req;

            if(a[i].c1.credit_score>highest){
                highest=a[i].c1.credit_score;
                index=i;
            }
        }
        else{
            printf("Rejected\n");
        }
    }

    printf("\nTotal Approved Loan Amount : %i\n",totalLoan);

    if(index!=-1){
        printf("Applicant with highest credit score : %s\n",
               a[index].Name);
        printf("Credit Score : %i\n",highest);
    }
    else{
        printf("No applicant was eligible.\n");
    }

    return 0;
}