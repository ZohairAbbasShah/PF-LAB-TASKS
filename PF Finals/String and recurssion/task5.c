
#include<stdio.h>
#include<string.h>
#include<ctype.h>

void lowercase(char dictionary[][30],int n){

    for(int i=0;i<n;i++){
        for(int j=0;dictionary[i][j]!='\0';j++){
            dictionary[i][j]=tolower((unsigned char)dictionary[i][j]);
        }
    }
}

int anagram(char word[],char ch,int i){

    if(word[i]=='\0'){
        return 0;
    }

    if(word[i]==ch){
        return 1+anagram(word,ch,i+1);
    }

    return anagram(word,ch,i+1);
}

int main(){

    int n;

    printf("Enter the number of dictionary words: ");
    scanf("%i",&n);

    if(n<1 || n>20){
        printf("Invalid number of words");
        return 0;
    }

    char dictionary[20][30];

    for(int i=0;i<n;i++){

        printf("Enter word %i: ",i+1);
        scanf("%29s",dictionary[i]);
    }

    lowercase(dictionary,n);

    char target[30];

    printf("Enter the target word: ");
    scanf("%29s",target);

    for(int i=0;target[i]!='\0';i++){
        target[i]=tolower((unsigned char)target[i]);
    }

    int total=0;

    printf("\nValid Anagrams:\n");

    for(int i=0;i<n;i++){

        int matches=0;

        if(strcmp(dictionary[i],target)!=0 &&
           strlen(dictionary[i])==strlen(target)){

            for(int j=0;target[j]!='\0';j++){

                int a=anagram(target,target[j],0);
                int b=anagram(dictionary[i],target[j],0);

                if(a==b){
                    matches++;
                }
            }

            if(matches==strlen(target)){
                printf("%s\n",dictionary[i]);
                total++;
            }
        }
    }

    printf("Total Anagrams: %i\n",total);

    return 0;
}
