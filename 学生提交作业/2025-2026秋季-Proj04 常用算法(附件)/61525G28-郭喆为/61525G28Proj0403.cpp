#include <iostream>
using namespace std;

int main() {
    int count = 0;


    for (int p = 2; p <= 4; ++p) {

        int q_max = 3 * p / (p - 1);
        for (int q = p; q <= q_max; ++q) {
            int pq = p * q;
            int _r = pq - p - q;
            if (_r <= 0) continue; // 避免分母为非正整数
            int r_max = 2 * pq / _r;
            for (int r = q; r <= r_max; ++r) {
                int pqr = p * q * r;
                int _s = pqr - q*r - p*r - p*q;
                if (_s <= 0) continue; // s需为正整数，分母必须为正数

                //  验证s是否为整数且s≥r
                if (pqr % _s != 0) continue;
                int s = pqr / _s;
                if (s >= r) {
                    cout << "solution: (" << p << "," << q << "," << r << "," << s << ")" << endl;
                    count++;
                }
            }
        }
    }

    cout << count << " integer solutions" << endl;

    /*
    1. 利用约束缩小范围
    2. 将分式转为整数等式（如qrs+prs+pqs+pqr=pqrs），便于确保都为整数
    3. 验证s≥r，确保满足条件
    */

    return 0;
}
