#include <iostream>
#include <cmath>
using namespace std;
const double PI = 3.14159265358;
int main() {
    double x, y;
    cin >> x >> y;      //？ 给出必要的提示信息
    double r = sqrt(x * x + y * y);
    double t = atan2(y, x);
    t = t * 180 / PI; 
    if (t < 0) {
        t += 360;
    }
    cout << "极坐标（"  << r<< "," << t<< "）" ;

    if (x == 0 && y == 0) {
        cout << "Origin" << endl;
    }
    else if (y == 0) {
        cout << "X axis" << endl;
    }
    else if (x == 0) {
        cout << "Y axis" << endl;
    }
    else if (x > 0 && y > 0) {
        cout << "First quadrant" << endl;
    }
    else if (x < 0 && y > 0) {
        cout << "Second quadrant" << endl;
    }
    else if (x < 0 && y < 0) {
        cout << "Third quadrant" << endl;
    }
    else { 
        cout << "Fourth quadrant" << endl;
    }
    return 0;
}