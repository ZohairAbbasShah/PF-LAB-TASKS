
#include<stdio.h>

int main(){
    int returnday;
    int dueday;
    int bookid;
    char booktitle[15];
    int nooflate[5];
    int i=0;
    int fine[5];

    FILE *fp1,*fp2;

    fp1=fopen("book_returns.txt","r");

    if(fp1==NULL){
        printf("File not found");
        return 1;
    }

    while(i<5 && fscanf(fp1,"%i %14s %i %i",
    &bookid,booktitle,&dueday,&returnday)==4){

        nooflate[i]=returnday-dueday;

        if(nooflate[i]<0){
            nooflate[i]=0;
        }

        fine[i]=nooflate[i]*20;
        i++;
    }

    int j=0;
    rewind(fp1);

    fp2=fopen("fine_report.txt","w");

    if(fp2==NULL){
        printf("Unable to create report");
        fclose(fp1);
        return 1;
    }

    int latereturn=0;
    int totalfine=0;
    int highest=0;
    int index=-1;

    while(fscanf(fp1,"%i %14s %i %i",
    &bookid,booktitle,&dueday,&returnday)==4){

        if(nooflate[j]>0){

            fprintf(fp2,"%i %s %i %i\n",
            bookid,booktitle,nooflate[j],fine[j]);

            latereturn++;
            totalfine+=fine[j];

            if(fine[j]>highest){
                highest=fine[j];
                index=bookid;
            }
        }

        j++;
    }

    printf("\nFinal Summary\n");
    printf("----------------------\n");
    printf("Total No of books returned : %i\n",i);
    printf("Number of late returns : %i\n",latereturn);
    printf("Total Fine collected : %i\n",totalfine);

    if(index!=-1){
        printf("Book ID with highest fine : %i\n",index);
    }

    fclose(fp1);
    fclose(fp2);

    return 0;
}
