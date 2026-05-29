#include <iostream>
using namespace std;
void Swap(double &p, double &q){
    double g=p;
    p=q;
    q=g;
}
void SortAnArray(double a[5]){
    for(int j=0;j<5;j++){for(int i=0; i<4-j;i++){
        if(a[i]>a[i+1]){
            Swap(a[i], a[i+1]);
        }
    }}
    for(int i=0;i<5;i++){
        cout<< a[i] << " ";
    }
}
int main(){
    double x[5];
    for(int i=0;i<5;i++){
      cin>>x[i];
    }
   SortAnArray(x);
   return 0;
}
    