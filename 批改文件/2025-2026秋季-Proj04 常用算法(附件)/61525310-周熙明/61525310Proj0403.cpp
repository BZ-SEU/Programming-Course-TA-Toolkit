#include<iostream>
#include<cmath>
int main() {
	using namespace std;
	int p = 2, q, r, s, i = 0;
	double s_c, q_max, r_max, r1, s1;
	while (p <= 4) {
		q = p;
		q_max = 3.0 * p / (p - 1);	//？ 实数计算有误差
		while (q <= q_max) {
			r = q;
			r1 = 1.0 - 1.0 / p - 1.0 / q;
			if (r1 <= 0) {
				q++;
				continue;
			}
			r_max = 2.0  / r1;	//？ 实数计算有误差
			while (r <= r_max) {
				s1 = (p * q * r - p * q - p * r - q * r);
				if (s1 <= 0) {
					r++;
					continue;
				}
				s_c = 1.0 * p * q * r / s1;		//? 实数计算有误差,应采用分数计算，获得s 
				s = s_c;
				if (fabs(s_c - s) < 1e-6) {
					cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
					i++;
				}
				r++;
			}
			q++;
		}
		p++;
	}
	cout << i << " integer solutions";
}
//通过计算判断s是否为整数，从而找到所有的整数解，相比于枚举s的方法，效率更高。