#include <iostream>
#include <string>
#include "hash.h"

using namespace std;

int Myhash(int k){
    return k%11;
}

int main() {
    cout<<"Linear probing: "<<endl;
    int k[] = {113, 117, 97, 100, 114, 108, 116, 105, 99};
    int n = sizeof(k)/sizeof(k[0]);

    HashtableLinear<int, int> t(11, Myhash);

    for(int i=0; i<n; i++){
          t.put(k[i], k[i]);
    }
    t.display();
    cout<<endl;
    cout<<"Chaining: "<<endl;
    Hashtable<int,int> ct(11, Myhash);
    for(int i=0; i<n; i++){
        ct.put(k[i], k[i]);
    }

    ct.display();
    return 0;
}