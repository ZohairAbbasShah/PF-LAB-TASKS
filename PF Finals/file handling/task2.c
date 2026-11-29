#include<stdio.h>
#include<string.h>

struct inventory{
   int ProductID;
   char ProductName[50];
   int Quantity;
   int UnitPrice;
};
struct sales{
   int ProductID;
   int sold;
};
int main(){
   FILE *fptr1,*fptr2,*fptr3;
   int revenue=0;
   fptr1=fopen("inventory.txt","r");
   fptr2=fopen("sales.txt","r");
   fptr3=fopen("updated_inventory.txt","w");
   struct inventory i;
      printf("%-20s %-20s %-15s %-10s","Product Id","Product Name","Quantity","Unit Price\n");
      printf("-------------------------------------------------------------------------------\n");
      while((fscanf(fptr1,"%i %s %i %i",&i.ProductID,i.ProductName,&i.Quantity,&i.UnitPrice))==4){
      printf("%-20i %-20s %-15i %-10i\n",i.ProductID,i.ProductName,i.Quantity,i.UnitPrice);
   }
   struct sales s;
      printf("\n%-20s %-10s","Product Id","Quantity Sold\n");
      printf("--------------------------------------------\n");
      while((fscanf(fptr2,"%i %i",&s.ProductID,&s.sold))==2){
      printf("%-20i %-10i\n",s.ProductID,s.sold);
   }
   rewind(fptr1);
   rewind(fptr2);
   int loweststock=99999;
   int lowestID;
   char lowestname[50];
   while(((fscanf(fptr2,"%i %i",&s.ProductID,&s.sold))==2) && ((fscanf(fptr1,"%i %s %i %i",&i.ProductID,i.ProductName,&i.Quantity,&i.UnitPrice))==4)){
      if(s.sold>i.Quantity){
         fputs("insufficient-stock\n",fptr3);
      }
      else{
         int newstock=i.Quantity-s.sold;
         fprintf(fptr3,"%i %s %i %i\n",i.ProductID,i.ProductName,newstock,i.UnitPrice);
         revenue+=s.sold*i.UnitPrice;
         if(newstock<loweststock){
            loweststock=newstock;
            lowestID=i.ProductID;
            strcpy(lowestname,i.ProductName);
         }
      }
   }
   printf("================\n");
   printf("Total revenue : %i",revenue);
   printf("\nProduct with lowest remaining stock:\n");
   printf("Product ID: %d\n",lowestID);
   printf("Product Name: %s\n",lowestname);
   printf("Remaining Stock: %d\n",loweststock);
   return 0;
}