//整数规划
#include<iostream>
#include<iomanip>
#include<cmath>
using namespace std;

int main() {
	int p, q, r, s, n = 0;
	double s0;

	for (p = 2; p <= 4; p++) {
		int maxq = floor(3 / (1 - 1.0 / p) + 0.5);
		for (q = p; q <= maxq; q++) {
			if (1.0 / p + 1.0 / q >= 1) continue;
			int maxr = floor(2 / (1 - 1.0 / p - 1.0 / q) + 0.5);
			for (r = q; r <= maxr; r++) {
				if (1.0 / p + 1.0 / q + 1.0 / r >= 1) continue;
				s0 = 1.0 / (1 - 1.0 / p - 1.0 / q - 1.0 / r);
				s = floor(s0 + 0.5);
				if (fabs(s - s0) < 1e-6) {
					cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;;
					n++;
				}
			}
		}
	}
	cout << n << " integer solutions" << endl;
}
//计算q和r的边界时，进行四舍五入，避免浮点数不精确计算带来的副作用。当前2或3项相加已经超过1时结束当次循环提高效率。