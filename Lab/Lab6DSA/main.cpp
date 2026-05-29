#include <iostream>
#include"LinkedList.h"
using namespace std;
int calcSum(LinkedList<int>& l) {
    if (l.isEmpty()) return 0;
    int s = 0;
    Node<int>* p = l.pfirst;
    do {
        s = s + p->info;
        p = p->next; 
    } while (p != l.pfirst);
    
    return s;
}

int returnBiggest(LinkedList<int>& l){
    if(l.isEmpty()) return 0;
    Node<int>*p = l.pfirst;
    int b= p->info;
    do{
        if(p->info>b){
            b=p->info;
        }
        p = p->next;
    }while (p != l.pfirst);

    return b;
}

//Homework

int smallestSecondElement(LinkedList<int>& l){
if(l.isEmpty() || l.pfirst->next==l.pfirst) return 0;
 int s=1800;
 int sm=1800;
 Node<int>* p=l.pfirst;
 while (p != NULL) {
        if (p->info < s) {
            sm = s;
            s = p->info;
        } 
        else if (p->info > s && p->info < sm) {
            sm = p->info;
        }
        p = p->next;
    }
    return sm;
}

void rmDuplicates(LinkedList<int>& l, LinkedList<int>& ld ){
    Node<int>* p=l.pfirst;
    while(p!=NULL){
        Node<int>* pp=p->next;
        while(pp!=NULL){
            if(pp->info == p->info){
                ld.addLast(pp->info);
                Node<int>* d=pp;
                pp=pp->next;
                if(d->prev!=NULL) d->prev->next=d->next;
                if(d->next!=NULL) d->next->prev=d->prev;
                if(d==l.plast) l.plast=d->prev;
                delete d;
            }else{pp=pp->next;}
        }
        p=p->next;
    }
}

struct Tuple{
    int a;
    int b;
};

void sortTup(LinkedList<Tuple>& l){
    if(l.isEmpty() || l.pfirst->next==NULL) return;
    Node<Tuple>*p=l.pfirst;
    while(p!=NULL){
        Node<Tuple>* q= p->next;
        while(q!=NULL){
        if(p->info.b>q->info.b ){
            Tuple x=p->info;
            p->info=q->info;
            q->info=x;
        }
      q=q->next;
    }
    p=p->next;
    }
}

void printTup(LinkedList<Tuple>& tl){
    cout<<"[";
 Node<Tuple>* h=tl.pfirst;
    while(h!=NULL){
        cout<<"("<<h->info.a<<","<<h->info.b<<")";
        h=h->next;
        if(h!=NULL){
            cout<<", ";
        }
    }
cout<<"]"<<endl;
}

int main(){
    LinkedList<int> list;
    LinkedList<int> list1;
    LinkedList<int> list2;
    LinkedList<int> lm;
    LinkedList<Tuple> tl;
    int a[]={13,26,54,32,43, 43, 13, 32};
    int n;

    for(int i=0; i<8; i++){
        list.addLast(a[i]);
    }
    cout<<"The sum is: "<<calcSum(list)<<endl;
    cout<<"the biggest element is: "<<returnBiggest(list)<<endl;
    cout<<"Chose a number for ex3: "<<endl;
    Node<int>*p=list.pfirst;
    cin>>n;
   if (p != NULL) {
        do {
            if (p->info < n) {
                list1.addLast(p->info);
            } else {
                list2.addLast(p->info);
            }
            p = p->next;
        } while (p != list.pfirst);
    }
    cout<<"List 1 lower than "<<n<<endl;
    list1.printList();
    cout<<"List 2 higher or equal than "<<n<<endl;
    list2.printList();
    cout<<"ex4 test: "<<endl;
    list.printDuplicates();

    cout << "Circularity test: ";
      if (list.pfirst->prev == list.plast) {
    cout << "pfirst->prev is pointing at the last element (" << list.pfirst->prev->info << "), so it's circular." << endl;
      } else {
    cout << "The list is not circular" << endl;
      }

    //homework

    cout<<"The smallest second element is: "<<smallestSecondElement(list)<<endl;
    rmDuplicates(list, lm);
    cout<<"The list without duplicate values: ";
    list.printList();
    cout<<endl;
    cout<<"The new list is: ";
    lm.printList();
    cout<<endl;
    
    tl.addLast({2, 5});
    tl.addLast({1, 2});
    tl.addLast({4, 4});
    tl.addLast({2, 3});
    tl.addLast({2, 1});

    cout<<"the list before: ";
    printTup(tl);
    cout<<"The list after: ";
    sortTup(tl);
    printTup(tl);
    return 0;

}

//LinkedList.h

#include <stdio.h>
#include <stdlib.h>
#include <iostream>

using namespace std;

//doubly linked list

template <typename T>
struct Node
{ //structure for a list's node; it has the node's info and 2 pointers
    T info;
    Node <T> *next; //pointer to the next node
    Node <T> *prev; //pointer to the previous node
};

template <typename T>
class LinkedList
{
    public:
        Node <T> *pfirst; //pointer to the first node - start of the list
        Node <T> *plast; //pointer to the last node - end of the list

    void printDuplicates() {
    if (isEmpty()) return;
    Node<T>* p = pfirst;
    do {
        Node<T>* q = p->next;
        int f = 0;
    
        while (q != pfirst) {
            if (p->info == q->info) {
                f = 1;
                break;
            }
            q = q->next;
        }

        if (f == 1) {
            Node<T>* c = pfirst;
            int z = 0;
            while (c != p) {
                if (c->info == p->info) {
                    z = 1;
                    break;
                }
                c = c->next;
            }
            if (z == 0) {
                cout << p->info << " is a duplicate." << endl;
            }
        }
        p = p->next;
    } while (p != pfirst);
}
    void addFirst(T x) {
    Node<T> *paux = new Node<T>;
    paux->info = x;

    if (pfirst == NULL) {
        pfirst = plast = paux;
        paux->next = pfirst;
        paux->prev = pfirst;
    } else {
        paux->next = pfirst;
        paux->prev = plast;
        pfirst->prev = paux;
        plast->next = paux;
        pfirst = paux;
    }
}

    void addLast(T x) {
    Node<T> *paux = new Node<T>;
    paux->info = x;

    if (pfirst == NULL) {
        pfirst = plast = paux;
        paux->next = pfirst; 
        paux->prev = pfirst; 
    } else {
        paux->prev = plast;
        paux->next = pfirst; 
        plast->next = paux;
        pfirst->prev = paux; 
        plast = paux;
    }
}

    T getInfo (Node<T>* p)
    {
		//return info from a specific node
        return p->info;
    }

    void removeFirst() {
    if (pfirst != NULL) {
        Node<T>* paux = pfirst;
        if (pfirst == plast) {
            pfirst = plast = NULL;
        } else {
            pfirst = pfirst->next;
            pfirst->prev = plast;
            plast->next = pfirst;
        }
        delete paux;
    } else {
        cout << "The list is empty" << endl;
    }
}

    void removeLast() {
    if (plast != NULL) {
        Node<T> *paux = plast;
        if (pfirst == plast) {
            pfirst = plast = NULL;
        } else {
            plast = plast->prev;
            plast->next = pfirst;
            pfirst->prev = plast;
        }
        delete paux;
    } else {
        cout << "The list is empty" << endl;
    }
}

    Node <T>* findFirstOccurrence(T x) {
    if (isEmpty()) return NULL;
    Node <T> *paux = pfirst;
    do {
        if (paux->info == x) return paux;
        paux = paux->next;
    } while (paux != pfirst);
    return NULL;
}

Node <T>* findLastOccurrence(T x) {
    if (isEmpty()) return NULL;
    Node <T> *paux = plast;
    do {
        if (paux->info == x) return paux;
        paux = paux->prev;
    } while (paux != plast);
    return NULL;
}

    void removeFirstOccurrence(T x)
    {
        //remove the first node which has the info x
        Node <T> *px;

        px = findFirstOccurrence(x); //px must be removed

        if (px != NULL)
        {//we must re-link the pointers
            if (px->prev != NULL)
                px->prev->next = px->next;

            if (px->next != NULL)
                px->next->prev = px->prev;

            if (px->prev == NULL) // if px == pfirst
                pfirst = px->next;

            if (px->next == NULL) // if px == plast
                plast = px->prev;

            delete px; //now we can delete it
        }
    }

    void removeLastOccurrence(T x)
    {
        //remove the last node which has the info x
        Node <T> *px;

        px = findLastOccurrence(x);

        if (px != NULL)
        {
            if (px->prev != NULL)
                px->prev->next = px->next;

            if (px->next != NULL)
                px->next->prev = px->prev;

            if (px->prev == NULL) // if px == pfirst
                pfirst = px->next;

            if (px->next == NULL) // if px == plast
                plast = px->prev;

            delete px;
        }
    }

    int isEmpty()
    { //check if the list is empty
        return (pfirst == NULL);
    }

   void printList() { // One clear definition
    if (pfirst == NULL) return;
    Node<T> *p = pfirst;
    do {
        cout << p->info << " ";
        p = p->next;
    } while (p != pfirst); 
    cout << endl;
}

    LinkedList()
    { //constructor
        pfirst = plast = NULL;
    }

};

