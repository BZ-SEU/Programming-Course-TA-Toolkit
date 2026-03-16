#include<iostream>
#include<cmath>
using namespace std;

int main() {
	int num{ 0 };
	int p, q, r;
	double s;
	for (p = 2; p <= 4; ++p) {
		for (q = p; q <= 3.0 / (1.0 - 1.0/ p)+0.5; ++q) {
			if (fabs(1.0 - 1.0 / p - 1.0 / q) < 1e-5) {
				continue;//分母不为0
			}
			for (r = q; r <= 2.0 / (1.0 - 1.0 / p - 1.0 / q)+0.5; ++r) {
				if (fabs(1.0 - 1.0/ p - 1.0/ q - 1.0/ r )< 1e-5) {
					continue;
				}
				s = 1.0 / (1.0 - 1.0 / p - 1.0 / q - 1.0 / r);
				if (fabs(fmod(s, 1.0)) < 1e-5 && s >= r) {
					num += 1;
					std::cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
				}
			}
		}
	}
	std::cout << num << " integer solutions";
}

//老师我的答案只有4个QAQ，我去除了分母为0 的情况，还为double变量加了可能存在的误差
//但是还是不行，不知道怎么改