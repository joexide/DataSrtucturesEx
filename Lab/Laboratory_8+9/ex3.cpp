#include <iostream>
#include <stdio.h>
#include <math.h>
#include <algorithm>

using namespace std;

template<typename T>
class BinarySearchTree {
public:
    BinarySearchTree<T> *root, *left_son, *right_son, *parent;
    T *pinfo;

    BinarySearchTree() {
        left_son = right_son = NULL;
        root = this;
        pinfo = NULL;
    }

    void setInfo(T info) {
        pinfo = new T;
        *pinfo = info;
    }

    void insert(T x) {
        if (pinfo == NULL)
            setInfo(x);
        else
            insert_rec(x);
    }

    void insert_rec(T x) {
        int next_son = (x <= (*pinfo)) ? 0 : 1;
        if (next_son == 0) {
            if (left_son == NULL) {
                left_son = new BinarySearchTree<T>;
                left_son->pinfo = new T;
                *(left_son->pinfo) = x;
                left_son->left_son = left_son->right_son = NULL;
                left_son->parent = this;
                left_son->root = root;
            } else left_son->insert_rec(x);
        } else {
            if (right_son == NULL) {
                right_son = new BinarySearchTree<T>;
                right_son->pinfo = new T;
                *(right_son->pinfo) = x;
                right_son->left_son = right_son->right_son = NULL;
                right_son->parent = this;
                right_son->root = root;
            } else right_son->insert_rec(x);
        }
    }

    int getHeight() {
        if (pinfo == NULL) return 0;

        int l= 0;
        int r= 0;

        if (left_son != NULL) l = left_son->getHeight();
        if (right_son != NULL) r = right_son->getHeight();

        return 1 + max(l, r);
    }

    int getHeightDifference() {
    
    if (pinfo == NULL) return 0;

    int l = 0;
    int r = 0;

    
    if (left_son != NULL)  l = left_son->getHeight();
    

    
    if (right_son != NULL)  r = right_son->getHeight();
    

    
    return l - r;
}
};

int main() {
    BinarySearchTree<int> *a = new BinarySearchTree<int>();

    a->insert(10);
    a->insert(5);
    a->insert(15);
    a->insert(3);
    a->insert(7);
    a->insert(12);
    a->insert(20);
    a->insert(2);

    
    cout<<"Difference between left and right height at root: "<< a->getHeightDifference();

    return 0;}