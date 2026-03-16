#include<iostream>
using namespace std;
int main() {
	int n = 0;
	for (int p = 2; p <= 4; p++) {
		int max_q = 3.0 / (1.0 - 1.0 / p) + 1;
		for (int q = p; q <= max_q; q++) {
			double x1 = 1.0 - 1.0 / p - 1.0 / q;
			if (x1 <= 0)
				continue;
			int max_r = 2.0 / x1 + 1;
			for (int r = q; r <= max_r; r++) {
				double x2 = 1.0 - 1.0 / p - 1.0 / q - 1.0 / r;
				if (x2 <= 0)
					continue;
				double s_double = 1.0 / x2;
				int s = (int)(s_double + 0.0001);
				if (s >= r && p * q * r * s == q * r * s + p * r * s + p * q * s + p * q * r) {
					cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
					n++		//£¿ ÉÙ £»
				}
			}
		}
	}
	cout << n << "integer solutions" << endl;
	return 0;
}