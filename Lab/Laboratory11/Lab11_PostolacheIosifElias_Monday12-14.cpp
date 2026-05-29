//ex1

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

//ex2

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

//hash.h 

#include <string.h>
#include "Linked_list.h"
#include <iostream>

using namespace std;

//struct for each element - has key and value
template<typename Tkey, typename Tvalue> struct elem_info {
    Tkey key;
    Tvalue value; };

//implementation of Hashtable using LinkedList
template<typename Tkey, typename Tvalue> class Hashtable {
    private:
    //we have a list for each key! (an array of lists)
        LinkedList<struct elem_info<Tkey, Tvalue> > *H;
        int HMAX;
        //pointer to a hash function, of a certain type
        int (*hash)(Tkey);

        public:
            Hashtable(int hmax, int (*h) (Tkey)) {
	                HMAX = hmax;
	                hash = h;
	                H = new LinkedList<struct elem_info<Tkey,Tvalue> > [HMAX];
				}

			//add the pair (key, value)
			void put(Tkey key, Tvalue value)
			{
            	struct list_elem<struct elem_info<Tkey, Tvalue> > *p;
            	struct elem_info<Tkey, Tvalue> info;

            	//transform using the hash function
            	int hkey = hash(key);
				//first element of the list H[hkey]
            	p = H[hkey].pfirst;

            	while (p != NULL)
                {
					//if we find an element of this key, we will replace it  
	                if (p->info.key == key)
	                    break;
                    p = p->next;
                }

                if (p != NULL) //element which already has a key
                    p->info.value = value;
                else //element which does not have a key
                {
                    info.key = key;
                    info.value = value;
                    H[hkey].addLast(info);
                }
            }

	            //return value of a certain key
            Tvalue get(Tkey key)
                {
                     struct list_elem<struct elem_info<Tkey, Tvalue> > *p;

                        int hkey = hash(key);
                         p = H[hkey].pfirst;

                         while (p != NULL)
                        {
                            if (p->info.key == key) break;
                            p = p->next;
                        }

                        if (p != NULL)
                            return p->info.value;
                        else
                        {
                            fprintf(stderr, "Error 101 - The key does not exist in the hashtable\n");
                            Tvalue x;
                            return x;
                        }
                }

            //verify if the element with a certain key exists
            int hasKey(Tkey key)
            {
                struct list_elem<struct elem_info<Tkey, Tvalue> > *p;

                int hkey = hash(key);
                p = H[hkey].pfirst;

                while (p != NULL)
                {
                    if (p->info.key == key)
                        break;
                    p = p->next;
                }

                if (p != NULL)
                    return 1;
                else
                    return 0;
            }


            //display method
            void display() {
                for(int i=0; i<HMAX; i++){
                    cout<<i<<": ";
                    struct list_elem<struct elem_info<Tkey, Tvalue>> *p = H[i].pfirst;
                    while(p != NULL){
                        cout<< "[" << p->info.key <<"] -> ";
                        p=p->next;
                    }
                    cout<<"NULL"<<endl;
                }
            }

};

//The structure for Liner hashtable
template<typename Tkey, typename Tvalue> class HashtableLinear {
private:
    struct elem_info<Tkey, Tvalue> *table;
    bool *occupied;
    int HMAX;
    int (*hash)(Tkey);

public:
    HashtableLinear(int hmax, int (*h)(Tkey)) {
        HMAX = hmax;
        hash = h;
        table = new struct elem_info<Tkey, Tvalue>[HMAX];
        occupied = new bool[HMAX]{false};
    }

    void put(Tkey key, Tvalue value) {
        int index = hash(key) % HMAX;
        int start = index;
        while (occupied[index]) {
            if (table[index].key == key) break;
            index = (index + 1) % HMAX; 
            if (index == start) return; 
        }
        table[index] = {key, value};
        occupied[index] = true;
    }

    void display() {
        for (int i = 0; i < HMAX; i++) {
            cout << i << ": ";
            if (occupied[i]) cout << table[i].key;
            else cout << "empty";
            cout << endl;
        }
    }
};