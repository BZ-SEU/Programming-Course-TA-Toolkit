#include <iostream> // 代码命名不正确！
using namespace std;

int main() {
    int count = 0; // 用于统计整数解的总数
    // 枚举p的可能值，根据式-2，p的范围是2≤p≤4
    for (int p = 2; p <= 4; p++) {
        // 计算q的上界：3/(1-1/p)，为避免浮点误差，适当放大范围，这里取上界的整数部分并加1
        int q_max = 3.0 / (1 - 1.0 / p) + 1;
        // 枚举q的可能值，满足p≤q且q≤q_max
        for (int q = p; q <= q_max; q++) {
            // 计算r的上界：2/(1-1/p-1/q)，同样适当放大范围
            double denom_r = 1 - 1.0 / p - 1.0 / q;
            int r_max = 2.0 / denom_r + 1;
            // 枚举r的可能值，满足q≤r且r≤r_max
            for (int r = q; r <= r_max; r++) {
                // 计算1/s = 1 - 1/p - 1/q - 1/r，进而得到s的表达式
                double denom_s = 1 - 1.0 / p - 1.0 / q - 1.0 / r;
                // 若分母为0或负数，说明无有效s，跳过
                if (denom_s <= 0) continue;
                int s = 1.0 / denom_s;
                // 验证s是否为正整数且s≥r
                if (s > 0 && 1.0 / s == denom_s && s >= r) {
                    cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
                    count++;
                }
            }
        }
    }
    cout << "*** " << count << " integer solutions" << endl;

   
    return 0;
}

// 关于枚举控制的思考（注释形式）：
    // 1. 对p，直接根据式-2的2≤p≤4进行枚举，范围极小。
    // 2. 对q，利用p的当前值计算上界3/(1-1/p)，并保证q≥p，这样缩小了q的枚举范围。
    // 3. 对r，利用p和q的当前值计算上界2/(1-1/p-1/q)，并保证r≥q，进一步缩小范围。
    // 4. 对s，通过公式推导s=1/(1-1/p-1/q-1/r)，再验证其是否为正整数且s≥r，避免了无意义的枚举。
    // 这种分层枚举且每层都利用前层的结果缩小范围的方式，既保证了结果的正确性，又极大地提高了求解效率，避免了不必要的循环。
