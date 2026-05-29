#include<iostream>
using namespace std;
 struct Date {
        unsigned int d;
        unsigned int m;
        unsigned int y;
    };
bool Bis(int a){
    return(a%400==0) || (a%4==0 && a%100 !=0);
}

int daysperMonth(int m, int y){
    switch(m){
        case 2: if(Bis(y)){return 29;} else {return 28;}
        case 4: return 30;
        case 6: return 30;
        case 9: return 30;
        case 11: return 30;
        default: return 31;

    }
}
void isValid(Date date, int &a){
        if(date.y < 1 || date.m<1 || date.m > 12){a = 0; return;}
        if(date.d >=1 && date.d <= daysperMonth(date.m, date.y)){
            a=1;
        } else {a=0;}
    }

    Date nDate(Date date){
        date.d++;
        if(date.d > daysperMonth(date.m, date.y)){
            date.d = 1;
            date.m++;
            if(date.m > 12){
                date.m = 1;
                date.y++;
            }
        }
     return date;   
    }
  Date pDate(Date date) {
    date.d--;
    if(date.d==0){
        date.m--;
        if(date.m == 0){
            date.m =12;
            date.y--;
        }
        date.d = daysperMonth(date.m, date.y);
    }
    return date;
  }  
int main(){
   Date date;
   int a=0;
   if (!(cin >> date.d >> date.m >> date.y)) return 0;
   isValid(date, a);
   if(a==1){
    cout<<"The date is valid."<< endl;
    Date to = nDate(date);
    Date ye = pDate(date);
    cout<< "Tommorow: " << to.d << " " << to.m << " " << to.y << endl;
    cout<< "Yesterday: " << ye.d << " " << ye.m << " " << ye.y << endl; 
   }
  else {
    cout << "The date is invalide!"<< endl;
  }

  return 0;

}