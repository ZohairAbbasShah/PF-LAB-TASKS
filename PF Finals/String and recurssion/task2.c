#include<stdio.h>
#include<ctype.h>
#include<string.h>

void lower(char feedback[]){
       for(int j=0;feedback[j]!='\0';j++){
         feedback[j]=tolower((unsigned char) feedback[j]);
        }
}

int countWords(char text[],char word[],int p){
    if(text[p]=='\0'){
        return 0;
    }
    if(strncmp(&text[p],word,strlen(word))==0){
        return 1 + countWords(text,word,p+1);
    }
    return countWords(text,word,p+1);
}


int main(){
    int n;
    
    int late=0,broken=0,refund=0;
    printf("Enter the total no of feedback : ");
    scanf("%i",&n);
    getchar();
    int total[n];
    char feedback[n][100];
    for(int i=0;i<n;i++){
        printf("Feedback %i: ",i+1);
        fgets(feedback[i],100,stdin);
        feedback[i][strcspn(feedback[i],"\n")]='\0';
        lower(feedback[i]);
    }
    for(int i=0;i<n;i++){
        late=countWords(feedback[i],"late",0);
        broken=countWords(feedback[i],"broken",0);
        refund=countWords(feedback[i],"refund",0);
        total[i]=late+broken+refund;
    }

    int high=0;
    int highest=total[0];
    int highestindex;
    for(int i=0;i<n;i++){
        printf("Feedback %i : %i - ",i+1,total[i]);
        if(total[i]>=2){
            printf("High priority\n");
            high++;
            if(total[i]>highest){
                highest=total[i];
                highestindex=i;
            }
        }
        else{
            printf("Normal\n");
        }
    }
    printf("Total number of highest priority %i\n",high);
    printf("Feedback with highest priority %i\n",highestindex+1);

   return 0;
}
