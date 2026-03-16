#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int count = 0;

    // 第一层循环——关于p的取值(2, 3, 4)
    for (int p = 2; p <= 4; p++) {
        int qmax = 3 / (1.0 - 1.0 / p);    // 计算p取值下q取值的上限

        // 第二层循环——关于q的取值(p <= q <= qmax)
        for (int q = p; q <= qmax; q++) {

            // 计算分母开始考虑除零
            double denominator = 1.0 - 1.0 / p - 1.0 / q;
            if (denominator <= 0)
            {
                continue;
            }

            int rmax = 2 / denominator;    // 计算q取值下r取值的上限

            // 第三层循环——关于r的取值(q <= r <= rmax)
            for (int r = q; r <= rmax; r++) {
                
                denominator = 1.0 - 1.0 / p - 1.0 / q - 1.0 / r;
                if (denominator <= 0)
                {
                    continue;
                }

                double s_double = 1.0 / denominator;
                int s = static_cast<int>(s_double + 0.0001);

                // 第一层条件——验证s是否为整数且满足大小关系
                if (s >= r && fabs(s_double - s) < 1e-6) {
                    // 第二层条件——验证方程是否成立
                    double sum = 1.0 / p + 1.0 / q + 1.0 / r + 1.0 / s;
                    if (fabs(sum - 1.0) < 1e-6) {
                        cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
                        count++;
                    }
                }
            }
        }
    }

    cout << "*** " << count << " ingeter solutions" << endl;

    return 0;
}

/*
关于枚举控制的正确性和效率考虑：
    按照p→q→r的顺序枚举，符合约束条件 0<=p<=q<=r<=s，同时排除分母为0或者s不为整数的情况
*/