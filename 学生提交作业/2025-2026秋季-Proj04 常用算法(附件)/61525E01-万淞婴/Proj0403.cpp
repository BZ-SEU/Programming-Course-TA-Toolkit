#include<iostream>
using namespace std;
int F(int f, int q) {
	int a = f;
	int b = q;
	int r = f % q;
	while (f % q != 0) {
		f = q;
		q = r;
		r = f % q;
	}
	return  q;
}
int main() {
	int p, q, r, s;
	int count = 0;
	for (p = 2; p <= 4; p++) {
		for (q = p; q <= 6; q++) {
			double m = 2 / (1 - 1 / static_cast<double>(p) - 1 / static_cast<double>(q));
			for (r = q; r <= static_cast<int>(m) + 1; r++) {
				int i1 = (p * q )/ (F(p, q));
				
				int mu = (i1 * r) / F(i1, r);
				int zi = mu / p + mu / q + mu / r;
				int d = F(mu, zi);
				if (zi/d == mu/d - 1) {
					s = mu/d ;
					cout << p << "  " << q << "  " << r << "  " << s << endl;
					count++;
				}
			}
		}
	}
	cout << count << "  integer solutions" << endl;
}
//p，q取值较少，r通过数据类型转化，s通过前三个最大公倍数确定 
