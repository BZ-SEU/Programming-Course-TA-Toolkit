#include <iostream>
#include <iomanip>
using namespace std;

// 递归方式求第i次反弹高度
double high(double h, double r, int i) {
    if (i == 1) return h * r;
    else return high(h*r,r,i-1);
}

int main() {
    double h, r;
    int n;
    cout << "请输入初始高度、反弹率、反弹次数：" << endl;
    cin >> h >> r >> n;

    double totalDistance = h; // 初始下落的高度
    cout << "次数   总路程   反弹高度" << endl;
    for (int i = 1; i <= n; i++) {
        double height = high(h, r, i);
        // 每次反弹后会再下落相同高度（除了最后一次反弹后不再下落），所以总路程要加上2倍的反弹高度（上去和下来）
        cout << right << setw(2) << i << right << setw(10) << fixed << setprecision(2) << totalDistance << right << setw(10) << height << endl;
        if (i < n) {
            totalDistance += 2 * height;
        }
    }

    return 0;
}

/*
设计思想说明：
a) 递推算法设计思想：
   从初始高度开始，每次将当前高度乘以反弹率，循环i次，即可得到第i次的反弹高度。通过循环逐步迭代计算，过程直观且高效。

   递归算法设计思想：
   定义递归函数，当i=1时，直接返回初始高度乘以反弹率；当i>1时，递归调用函数，参数为上一次的反弹高度（h*r）、反弹率r和i-1，直到达到递归终止条件。

b) 算法选择分析：
   递推算法更好。理由如下：
   递推算法的时间复杂度为O(n)，空间复杂度为O(1)，效率更高。
   递归算法在n较大时可能会出现栈溢出的风险，空间复杂度较高。
   递推的逻辑更直观，易于理解和实现，在这种简单的迭代场景下优势明显。
   (但递归代码量更少，可读性其实强于递推)
*/