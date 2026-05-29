#include<iostream>
#include<string>
#include "hash.h"

using namespace std;    

int Convert4digits(long long k){
    return (int)(k%10000);
}

int main() {
    Hashtable<long long, string> pd(10000, Convert4digits);

    long long CNP = 5060313297246LL;
    pd.put(CNP, "Postolache Iosif-Elias");
    if(pd.hasKey(CNP)){
        cout<<"Stored value: "<<pd.get(CNP)<<endl;
        cout<<"Hash Index: "<<Convert4digits(CNP)<<endl;
    }
    return 0;
}