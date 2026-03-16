//整数规划
#include <iostream>
using namespace std;

int main() {
    int count = 0;
    for (int p = 2; p <= 4; p++) {
        int qmax = 3 * p / (p - 1);
        for (int q = p; q <= qmax; q++) {   //？ 实数计算误差，q枚举范围错
            int den = p * q - p - q;
            if (den <= 0) 
                continue;
            int rmax = 2 * p * q / den; //？ 实数计算误差，r枚举范围错
            for (int r = q; r <= rmax; r++) {
                double sum = 1.0 / p + 1.0 / q + 1.0 / r;
                double _s = 1 - sum;
                if (_s <= 0)
                    continue;
                int s = 1 / _s;
                if (s >= r && 1.0 / s == _s) {      //？ 实数计算误差，直接用分数计算，验证题目的约束条件
                    cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
                    count++;
                }
            }
        }
    }
    cout << count << " integer solutions" << endl;
    return 0;
}
//简述：因为p为正整数,2<=p<=4,所以可以逐个循坏；再求出对应的q的可能取值范围进行循环；以此类推将p,q,r限制住；
//最后通过方程解出s.
