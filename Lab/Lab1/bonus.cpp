#include<stdio.h>
int main(){
    int a,b;
    float y=0.7;
    char c='b';
    char s[]="mm grosime.";
    
    if(scanf("%d %d", &a, &b)==2){
        printf("Am %d pixuri si %d creioane de tip %c, %.2f %s \n", a, b, c, y, s);
        getchar();
        printf("*%4c**\n", getchar());
        getchar();
        printf("*%-4c**\n", getchar());
    }
    

}