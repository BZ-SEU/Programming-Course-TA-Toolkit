#include <iostream>
#include <cmath>
using namespace std;
bool check(double a, double b, double epsilon = 1e-9) {
    return fabs(a - b) < epsilon;
}
int main() {
    int count = 0;
    for (int p = 2; p <= 4; p++) {
        double d_p = 1.0 / p;
        double term1 = 1 - d_p;
        if (term1 <= 0) continue;
        int q_max = static_cast<int>(ceil(3.0 / term1));
        for (int q = p; q <= q_max; q++) {
            double d_q = 1.0 / q;
            double term2 = term1 - d_q;
            if (term2 <= 0) continue;
            int r_max = static_cast<int>(ceil(2.0 / term2));
            for (int r = q; r <= r_max; r++) {
                double d_r = 1.0 / r;
                double term3 = term2 - d_r;
                if (term3 <= 0) continue;
                int s = static_cast<int>(round(1.0 / term3));
                if (s >= r && check(d_p + d_q + d_r + 1.0 / s, 1.0)) {
                    cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
                    count++;
                }
            }
        }
    }
    cout << count << " integer solutions" << endl;
    
   // 枚举控制思考：先确定p、q、r的搜索范围，p限制在2到4，q根据p的取值。不断确定上限，r根据p和q的取值（同样用ceil）确定上限，缩小枚举范围。用check函数处理浮点数精度，避免了精度带来的结果误差。

   //效率方面，采用嵌套循环，并且给出多个判断分支，可以及时终止循环，避免浪费算力。
    return 0;
}

