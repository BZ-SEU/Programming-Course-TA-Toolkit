#include<iostream>
#include<cmath>
using namespace std;
int main() {
	int count = 0;
	for (int p = 2; p <= 4; p++) {
		if (1.0 - 1.0 / p < 1e-9) {
			continue;
		}
		for (int q = p; q <= 3.0 / (1.0 - 1.0 / p); q++) {
			if (1.0 - 1.0 / p - 1.0 / q < 1e-9) {
				continue;
			}
			for (int r = q; r <= 2.0 / (1.0 - 1.0 / p - 1.0 / q); r++) {
				double invs = 1.0 - 1.0 / p - 1.0 / q - 1.0 / r;
				if (invs <= 1e-9) {
					continue;
				}
				int s = static_cast<int>(1.0 / invs+1e-6);
				if(s>=r&&fabs(1.0/s-invs)<1e-6){
					cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
					count++;
				}
			}
		}
	}
	cout << "***  " << count << "  integer solution" << endl;
	return 0;
}
//对正整数p则是根据题目来确定范围，减少枚举
//对于q，通过P<=q<=3/(1-1/p)来确定其枚举范围
//r也是根据公式来确定
//s则是通过剩余值invs，以及四舍五入来确定的，并且通过fabs(1/s-剩余值)<1e-6来确保精度
//减少枚举次数来提高精度