#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

// 计算三次函数值
double cubic(double x, double a, double b, double c, double d) {
    return a * pow(x, 3) + b * pow(x, 2) + c * x + d;
}

//二分法求根
double bisection(double a, double b, double c, double d, double left, double right) {
    // 检查区间端点是否为根
    double f_left = cubic(left, a, b, c, d);
    if (fabs(f_left) < 1e-6) {
        return left;
    }
    double f_right = cubic(right, a, b, c, d);
    if (fabs(f_right) < 1e-6) {
        return right;
    }

    
    while (right - left > 1e-7) { //控制二分精度
        double mid = (left + right) / 2;
        double f_mid = cubic(mid, a, b, c, d);
        if (fabs(f_mid) < 1e-6) {
            return mid;
        }
       
        if (f_left * f_mid < 0) {
            right = mid;
            f_right = f_mid;
        }
        else {
            left = mid;
            f_left = f_mid;
        }
    }
}



int main() {
    double a, b, c, d;
    cin >> a >> b >> c >> d;

    double roots[3];  
    int rootCount = 0;

    // 遍历[-10, 10]区间
    for (int x = -10; x <= 10; ++x) {
        double left = x;
        double right = x + 1;
        double f_left = cubic(left, a, b, c, d);
        double f_right = cubic(right, a, b, c, d);

        // 二分求解
        if (f_left * f_right <= 0) {
            roots[rootCount++] = bisection(a, b, c, d, left, right);
            if (rootCount == 3) break;
        }
    }



    // 输出结果
    for (int i = 0; i < rootCount; ++i) {
        if (i > 0) cout << " ";
        cout.precision(6);  // 控制输出精度
        cout << roots[i];
    }
    cout << endl;

   
    // a) 正确性：在二分法开始前，先检查区间的左右端点是否满足|f(x)|<1e-6，若满足则直接返回端点作为根；

    //    效率：也许可以利用三次函数的导数f’(x)=3ax²+2bx+c找到极值点，缩小根的搜索区间
   
    
}