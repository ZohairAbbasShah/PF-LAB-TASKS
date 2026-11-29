
#include<stdio.h>

int main(){
    FILE *ptr1,*ptr2;

    ptr1=fopen("votes.txt","r");

    if(ptr1==NULL){
        printf("Cannot open the file");
        return 1;
    }

    char ch;
    int A=0,B=0,C=0;
    int valid=0,invalid=0;

    while((ch=fgetc(ptr1))!=EOF){

        if(ch=='\n' || ch=='\r'){
            continue;
        }

        if(ch=='A'){
            A++;
            valid++;
        }
        else if(ch=='B'){
            B++;
            valid++;
        }
        else if(ch=='C'){
            C++;
            valid++;
        }
        else{
            invalid++;
        }
    }

    fclose(ptr1);

    ptr2=fopen("election_results.txt","w");

    if(ptr2==NULL){
        printf("Cannot create the file");
        return 1;
    }

    fprintf(ptr2,"Election Results\n");
    fprintf(ptr2,"--------------------\n");
    fprintf(ptr2,"Candidate A Votes: %i\n",A);
    fprintf(ptr2,"Candidate B Votes: %i\n",B);
    fprintf(ptr2,"Candidate C Votes: %i\n",C);
    fprintf(ptr2,"Total Valid Votes: %i\n",valid);
    fprintf(ptr2,"Total Invalid Votes: %i\n",invalid);

    if(A>B && A>C){
        fprintf(ptr2,"Winner: Candidate A\n");
    }
    else if(B>A && B>C){
        fprintf(ptr2,"Winner: Candidate B\n");
    }
    else if(C>A && C>B){
        fprintf(ptr2,"Winner: Candidate C\n");
    }
    else{
        fprintf(ptr2,"ELECTION TIED\n");
    }

    fclose(ptr2);

    printf("Election results successfully generated.");

    return 0;
}
