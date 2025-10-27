#include<iostream>
using namespace std;
int main(){
    double x, y;
    cout << "请输入直角坐标(x, y)：";
    cin >> x >> y;
    int PI = 3.1415926;

    // 计算极径 r
    double r = sqrt(x * x + y * y);
    // 计算极角 theta
    double theta;

    if (x == 0 && y == 0) {
        theta = 0.0;
    }
    else if (x == 0) {
        theta = (y > 0) ? 90.0 : 270.0;
    }
    else if (y == 0) {
        theta = (x > 0) ? 0.0 : 180.0;
    }
    else {
        theta = atan2(y, x) * 180 / PI; // 弧度转角度
        if (theta < 0) {
            theta += 360;
        }
    }

    // 判断位置
    string position;
    if (x == 0 && y == 0) {
        position = "Origin";
    }
    else if (x == 0) {
        position = "Y axis";
    }
    else if (y == 0) {
        position = "X axis";
    }
    else if (x > 0 && y > 0) {
        position = "First quadrant";
    }
    else if (x < 0 && y > 0) {
        position = "Second quadrant";
    }
    else if (x < 0 && y < 0) {
        position = "Third quadrant";
    }
    else {
        position = "Fourth quadrant";
    }

    // 输出结果（与案例格式对齐，保留3位小数）
    cout << "极坐标（" << fixed << r << ", "
        << fixed  << theta << "）@ " << position << endl;

    return 0;
}