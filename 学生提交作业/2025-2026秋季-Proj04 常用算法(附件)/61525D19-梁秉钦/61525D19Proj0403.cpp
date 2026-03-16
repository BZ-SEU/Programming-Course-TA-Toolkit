#include<iostream>
using namespace std;
int f(int a, int b, int c, int d) {
	return a*b*c + a*b*d + a*c*d + b*c*d;
}
int main() {
	int p, q, r, s;
	int count = 0;
	for (int p = 2; p <= 4; p++) {
		for (int q = p; q <= 3 * p / (p - 1); q++) {
			if (p * q - p - q == 0) {//检查分母是否为0
				continue;
			}
			else {
				for (int r = q; r <= 2 * p * q / (p * q - p - q); r++) {
					for (int s = r; s <= 10000; s++) {
						if (f(p, q, r, s) == p * q * r * s) {
							cout << "solution: (" << p << ',' << q << ',' << r << ',' << s << ')' << endl;
							count++;
						}
					}

				}
			}
		}
	}
	cout << count << " integer solutions";
	return 0;
}
//p从2开始枚举，q从p开始枚举，r从q开始枚举，s从r开始枚举，得到pq后应该先检查分母是否为0，再继续执行代码