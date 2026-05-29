#include<iostream>
using namespace std;

struct Point {
    int coord_x, coord_y;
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
    Point p;
    p.reset();
    int N;
    cout << "Insert the dimension: "; 
    cin >> N;
    int op = -1, val; 
    while (op != 0) {
        cout << "\nPosition: (" << p.coord_x << ", " << p.coord_y << ")";
        cout << "\n1. moveX\n2. reset\n0. exit\n0ption: ";
        cin >> op;
      if (op == 1) {
            cout << "How many positions? ";
            cin >> val;
            if (p.coord_x + val >= 0 && p.coord_x + val <= N) {
                p.moveX(val);
            } else {
                cout << "Error, Moving outside boundaries (0-" << N << ")" << endl;
            }
        } 
        else if (op == 2) {
            p.reset();
        }
    }
    return 0;
}