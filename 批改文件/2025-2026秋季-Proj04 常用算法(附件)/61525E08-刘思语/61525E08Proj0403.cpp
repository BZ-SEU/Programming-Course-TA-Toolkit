#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int total = 0;
    for (int p = 2; p <= 4; ++p)
        for (int q = p; q <= 6; ++q)          // 解不等式发现6为其上界，以此控制枚举数
            for (int r = q; r <= 20; ++r) {   // 解不等式并一个个往小的整数试数据得出20，以此控制枚举数
                double l = 1.0 - 1.0 / p - 1.0 / q - 1.0 / r;
                if (l <= 0) continue;
                int s = 1.0 / l + 0.5;   // 四舍五入
                if (s >= r && fabs(1.0 / s - l) < 1e-6) {
                    cout << "solution: (" << p << ", " << q << ", " << r << ", " << s << ")\n";
                    ++total;
                }
            }
    cout << total << " integer solutions\n";
    return 0;
}