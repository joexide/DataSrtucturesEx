#include <iostream>
using namespace std;

class Point {
private:
    int coord_x, coord_y;

public: 
Point() {
        coord_x = 0;
        coord_y = 0;
    }
    Point(int x, int y) {
        coord_x = x;
        coord_y = y;
    }
    void setX(int x) { coord_x = x; }
    void setY(int y) { coord_y = y; }
    int getX() { return coord_x; }
    int getY() { return coord_y; }
    void reset() {
        coord_x = coord_y = 0;
    }
    void moveX(int x = 1) { coord_x += x; }
    void moveY(int y = 1) { coord_y += y; }
    void moveXY(int x = 1, int y = 1) {
        coord_x += x;
        coord_y += y;
    }
};

int main() {
    int N;
    cout << "Insert the dimension N: ";
    if (!(cin >> N)) return 0;
    Point p; 
    int op = -1, val;
    while (op != 0) {
        cout << "\nPosition: (" << p.getX() << ", " << p.getY() << ")";
        cout << "\n1. moveX\n2. reset\n3. set X\n0. exit\noption: ";
        cin >> op;
        if (op == 1) {
            cout << "How many positions? ";
            cin >> val;
            if (p.getX() + val >= 0 && p.getX() + val <= N) {
                p.moveX(val);
            } else {
                cout << "Error, Outside boundaries (0-" << N << ")" << endl;
            }
        } 
        else if (op == 2) {
            p.reset();
        }
        else if (op == 3) {
            cout << "New X value: ";
            cin >> val;
            if(val >= 0 && val <= N) p.setX(val);
            else cout << "Invalid value!" << endl;
        }
    }

    return 0;
}