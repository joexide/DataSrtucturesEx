#include<iostream>
using namespace std;

void display(int *p, int n){
    for(int i=0; i<n;i++){
     cout<<*p<<' ';
     p++;
    }
    

}

void reverse(int *p, int n){
        int *pp=p+(n-1);
        for(int i=n; i>0; i--){
            cout<<*pp<<' ';
            pp--;
        }
    }  

void replaceInPlace(int *p, int n){
    int *pp=p+(n-1);
    int q;
    while(p<pp){
    q=*p;
    *p=*pp;
    *pp=q;
    p++;
    pp--;
    }
}

char* getCounty(char *p){
   while(*p != ','){
    p++;
   }

   return p+2;
}

char* commaReplacer(char *p){
    char *pp = p; 
    while(*p != '\0'){
        if(*p == ','){
            *p = ' '; 
        }
        p++;
    }
    return pp;
}

int main(){

    int a[6]={1,2,3,4,5,6};
    cout<<"step 1: ";
    display(a,6);
    cout<<endl;
    cout<<"step 2: ";
    reverse(a,6);
    cout<<endl;
    cout<<"step 3: ";
    replaceInPlace(a,6);
    display(a,6);
    cout<<endl;
    
    char b[]="Slatina, OT";
    char *c=getCounty(b);
    cout<<"step 4: "<<c<<endl;

    char d[] = "College, of, London,";
    cout << "step 5 before: " << d << endl;
    commaReplacer(d);
    cout << "step 5 after: " << d << endl;

    return 0;
}