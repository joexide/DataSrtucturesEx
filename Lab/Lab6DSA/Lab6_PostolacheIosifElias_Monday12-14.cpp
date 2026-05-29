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

