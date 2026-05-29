#include <iostream>
#include<algorithm>

using namespace std;

template<typename T> class Heap {
    public:
        T *H;
        int currentDim, maxDim;

        Heap(int maxDim) {
            this->maxDim = maxDim;
            H = new T[this->maxDim];
            currentDim = -1;
        }

        void insertElement(T x) {
            if (currentDim == maxDim-1) {
                cout<< "Error!"<<endl;
                return;
            }
            currentDim++;
            H[currentDim] = x;
            filterUp(currentDim);
       }

	T peek() {
            if (currentDim == -1) {
                cout<< "Error!"<<endl;
                T x;
                return x;
            }

            return H[0];
        }

        T deleteElement() {
            if (currentDim == -1) {
                cout<< "Error!"<<endl;
                T x;
                return x;
            }

            T minValue = H[0];
            H[0] = H[currentDim];
            currentDim--;
            if (currentDim >= 0)
                        filterDown();

            return minValue;
        }

        void filterUp(int i) {
                while (i > 0) {
                    int parent = (i - 1) / 2;

                    if (H[parent] > H[i]) {
                        swap(H[parent], H[i]);
                        i = parent;
                    } else {
                        break;
                    }
                }
            }

    void filterDown() {
        int i = 0;

        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left <= currentDim && H[left] < H[smallest])
                smallest = left;

            if (right <= currentDim && H[right] < H[smallest])
                smallest = right;

            if (smallest != i) {
                swap(H[i], H[smallest]);
                i = smallest;
            } else {
                break;
            }
        }
    }

    void printHeap() {
            for (int i = 0; i <= currentDim; i++)
                cout << H[i] << " ";
            cout << endl;
        }

        //ex2

    T findMax() {
        if (currentDim == -1) {
            cout<< "our heap is empty!"<<endl;
            return -1;
        }

        int f = (currentDim + 1)/2;
        T max = H[f];

        for (int i =f + 1; i<= currentDim; i++) {
            if(H[i] > max) {
                max = H[i];
            }
        }

        return max;
    }

    //ex3 

    void HeapSort() {
        for(int i = (currentDim + 1)/2 -1; i>=0; i-- ){
            filterDownMax(i, currentDim);

        }

        
        for(int i=currentDim; i>0;i--){
            swap(H[0], H[i]);

            filterDownMax(0, i-1);
        }
    }

    void filterDownMax(int i, int l) {
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        
        if (left <= l && H[left] > H[largest])
            largest = left;

       
        if (right <= l && H[right] > H[largest])
            largest = right;

        if (largest != i) {
            swap(H[i], H[largest]);
            i = largest;
        } else {
            break;
        }
    }
}
};



int main() {
    Heap<int> heap(100);
    Heap<int> min_heap(13);

    heap.insertElement(25);
    heap.insertElement(17);

    heap.printHeap();

    cout << "Min element: " << heap.peek() << endl;
//ex1
   
   min_heap.insertElement(25);
   min_heap.insertElement(17);
   min_heap.insertElement(36);
   min_heap.insertElement(2);
   min_heap.insertElement(3);
   min_heap.insertElement(100);
   min_heap.insertElement(1);
   min_heap.insertElement(19);
   min_heap.insertElement(17);

   cout<<"min-heap after inserations: ";
   min_heap.printHeap();

   cout<<endl;

   //ex2

   cout<< "The largest element is: "<<min_heap.findMax()<<endl<<endl;

   //ex3

   min_heap.HeapSort();

   cout<< "Sorted heap: ";
   for(int i=0; i<9; i++){
    cout<<min_heap.H[i]<< " ";
   }
   cout<<endl<<endl;
   cout<<"Deleting all elements ";
   while(min_heap.currentDim >= 0) {
    cout<<" deleted: "<< min_heap.deleteElement() << ", remaining heap: "<<endl;
    min_heap.printHeap();
   }

  return 0;
}

