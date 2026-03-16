#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int count = 0;
    // 约束1：2 ≤ p ≤ 4
    for (int p = 2; p <= 4; ++p) {
        // 约束2：p ≤ q ≤ 3/(1-1/p)，放大搜索范围避免浮点误差
        int q_max = static_cast<int>(ceil(3.0 / (1 - 1.0 / p))) + 1;
        for (int q = p; q <= q_max; ++q) {
            // 约束3：q ≤ r ≤ 2/(1-1/p-1/q)，放大搜索范围
            double sum_pq = 1.0 / p + 1.0 / q;
            if (sum_pq >= 1) break; // 后续项无法满足和为1，提前终止      //？ 错误break
            int r_max = static_cast<int>(ceil(2.0 / (1 - sum_pq))) + 1;
            for (int r = q; r <= r_max; ++r) {
                double sum_pqr = sum_pq + 1.0 / r;
                if (sum_pqr >= 1) break; // 提前终止        //？ 错误break
                // 计算s：1/s = 1 - sum_pqr → s = 1/(1 - sum_pqr)
                double s_double = 1.0 / (1 - sum_pqr);
                int s = static_cast<int>(round(s_double)); // 四舍五入减少误差
                // 验证s是否为正整数且满足s ≥ r、等式成立
                if (s >= r && fabs(1.0 / p + 1.0 / q + 1.0 / r + 1.0 / s - 1.0) < 1e-6) {       //？ 采用分数计算更好
                    cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
                    count++;
                }
            }
        }
    }
    cout << count << " integer solutions" << endl;
    return 0;
}

/*
枚举控制的思路（保证正确性与效率）：
1. 缩小枚举范围：通过题目给出的约束式（式-2）确定p、q、r的上界，避免全量枚举；
2. 提前终止：当1/p+1/q≥1或1/p+1/q+1/r≥1时，后续项无法使和为1，直接终止当前循环；   //？ 错
3. 减少浮点误差：对边界值适当放大搜索范围，并通过四舍五入+等式验证确保s的正确性；
4. 有序枚举：利用p≤q≤r≤s的条件，避免重复枚举（如(p,q,r,s)与(q,p,r,s)不会重复出现）。
*/