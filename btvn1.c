#include<stdio.h>
#include<string.h>

struct car{
	char mode[30];
	int year;
	float price;
};
int main (){ 
    struct car myCar;
    strcpy (myCar.mode,"toyota");
    myCar.year = 2023;
    myCar.price=350000000;
    
    printf("thong tin cua xe :\n");
    printf("mode : %s\n",myCar.mode);
    printf("nam san xuat : %d\n",myCar.year);
    printf("price : %.0f VND\n",myCar.price);
    
    return 0;
}
