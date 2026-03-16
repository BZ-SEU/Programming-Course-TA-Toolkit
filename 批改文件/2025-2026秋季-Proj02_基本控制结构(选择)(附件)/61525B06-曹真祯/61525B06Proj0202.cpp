#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;

int main() {
    double x, y;
    cout << "请输入直角坐标 x,y :";
    cin >> x >> y;

    if (!cin) {
        cout << "输入错误！" << endl;
        return 1;
    }
       
    double r = sqrt(x * x + y * y);
    double theta = 0;
    const double PI = 3.14159265358979;
    cout << fixed << setprecision(3);

    if (x == 0 && y == 0) {
        cout << "极坐标: (0, 0) @ Origin" << endl;
        return 0;
    }
    else if (x == 0) {
        if (y > 0) theta = 90;
        else theta = 270;
        cout << "极坐标: (" << r << ", " << theta << ") @ Y axis" << endl;
    }
    else if (y == 0) {
        if (x > 0) theta = 0;
        else theta = 180;
        cout << "极坐标: (" << r << ", " << theta << ") @ X axis" << endl;
    }
    else {
        theta = atan2(y, x) * 180 / PI;
        if (theta < 0) theta += 360;

        string position;
        if (x > 0 && y > 0) position = "First quadrant";
        else if (x < 0 && y > 0) position = "Second quadrant";
        else if (x < 0 && y < 0) position = "Third quadrant";
        else position = "Fourth quadrant";

        cout << "极坐标: (" << r << ", " << theta << ") @ " << position << endl;
    }

    return 0;
}
