//坐标转换与定位
#include <iostream>
#include <cmath>
using namespace std;

//准备
int main(){
    double x, y;
    cout << "请输入坐标";
    cin >> x >> y;

    double r = sqrt(x * x + y * y); 
    double theta;
    theta = atan2(y, x) * 180 / 3.1415926;
    // 调整角度到0~360°范围
    if (theta < 0) {
        theta = theta + 360;
    }
    string position;

    // 分类判断位置,原点及坐标轴
    if (x == 0 && y == 0) {
        position = "Origin";
    }
    else if (x == 0 && y != 0) {
        position = "Y axis";
    }
    else if (y == 0 && x != 0) {
            position = "X axis";
    }
    //象限
    else {   
        if (x > 0 && y > 0) {
            position = "First quadrant";
        }
        else if (x < 0 && y > 0) {
            position = "Second quadrant";
        }
        else if (x < 0 && y < 0) {
            position = "Third quadrant";
        }
        else {  // x>0 && y<0
            position = "Fourth quadrant";
        }
    }

    // 输出结果
    cout << "极坐标("<< r << ", " << theta << ") @ " << position << endl;

    return 0;
}