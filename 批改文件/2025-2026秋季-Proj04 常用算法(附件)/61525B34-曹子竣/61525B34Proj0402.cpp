
#include <iostream>
#include <cmath>
using namespace std;

int main() {
    double a, b, c, d;
    cin >> a >> b >> c >> d;

    // 用3个普通变量存3个根，count记录找到的根数量
    double r1, r2, r3;
    int count = 0;

    // 遍历[-10,10]的每个长度1区间（x到x+1）
    for (double x = -10; x <= 10; x += 1) {
        double x1 = x;       
        double x2 = x + 1; 
        double f1 = a * x1 * x1 * x1 + b * x1 * x1 + c * x1 + d;
        double f2 = a * x2 * x2 * x2 + b * x2 * x2 + c * x2 + d;
        //判断端点处是否为根
        if (fabs(f1) < 1e-6) {
            if (count == 0) r1 = x1;  
            else if (count == 1) r2 = x1;
            else if (count == 2) r3 = x1; 
            count++; 
        }
       
        else if (f1 * f2 < 0) {
            //二分法
            //细节用left和right
            double left = x1, right = x2;
            // 循环条件：区间中点的f值还不满足≈0
            while (fabs(a * (left + right) / 2 * (left + right) / 2 * (left + right) / 2 + b * (left + right) / 2 * (left + right) / 2 + c * (left + right) / 2 + d) >= 1e-6) {
                double mid = (left + right) / 2; // 区间中点
                // 算f(mid)和f(left)
                double f_mid = a * mid * mid * mid + b * mid * mid + c * mid + d;
                double f_left = a * left * left * left + b * left * left + c * left + d;
                // 判断根在左半段还是右半段
                if (f_left * f_mid < 0) {
                    right = mid; // 根在左半段，移动右端点
                }
                else {
                    left = mid;  // 根在右半段，移动左端点
                }
            }
            // 找到根，存到对应的变量里
            double root = (left + right) / 2;
            if (count == 0) r1 = root;
            else if (count == 1) r2 = root;
            else if (count == 2) r3 = root;
            count++; // 根数量+1
        }

        // 找到3个根
        if (count == 3) {
            break;
        }
    }
    // 输出3个根
    cout << r1 << " " << r2 << " " << r3 << endl;

    return 0;
}
//a）如此考虑        
//b）用的二分法，可能还可以用求根公式（貌似有）法？？？       //？ 进一步阐述你的设计思路