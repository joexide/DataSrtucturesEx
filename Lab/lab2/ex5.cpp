#include <iostream>
using namespace std;

class Complex {
private: double real, imag;

public: Complex(double r = 0, double i = 0) {
        real = r;
        imag = i;
    }
   
    double getReal() { return real; }
    double getImag() { return imag; }
   
    Complex add(Complex a) {
        return Complex(real + a.real, imag + a.imag);
    }
   
    Complex multiply(Complex a) {
        double r = real * a.real - imag * a.imag;
        double i = real * a.imag + imag * a.real;
        return Complex(r, i);
    }
 
    void print() {
        cout << real << " + " << imag << "i" << endl;
    }
};

int main() {
    Complex nr1(3, 2); 
    Complex nr2(1, 7); 
    cout << "First number: "; nr1.print();
    cout << "Second number: "; nr2.print();
    Complex suma = nr1.add(nr2);
    cout << "Suma: "; suma.print();
    Complex produs = nr1.multiply(nr2);
    cout << "Produs: "; produs.print();
    return 0;
}