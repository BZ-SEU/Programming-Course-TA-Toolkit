//解不定方程
#include <iostream>
#include <cmath>

int caculate1(int p) {
	double result;
	result = 3.0 / (1.0 - 1.0 / p);
	return static_cast<int>(ceil(result))+1;
}

int caculate2(int p, int q) {
	double result;
	if (1.0 / (p * 1.0) + 1.0 / (q * 1.0) == 1) {
		return -1;
	}
	else {
		result = 2.0 / (1.0 - (1.0 / (p * 1.0)) - (1.0 / (q * 1.0)));
		return static_cast<int>(ceil(result))+1;
	}
}

bool check_formula(int p, int q, int r, int s) {
	//use int numbers to caculate exact result
	//1/p+1/q+1/r+1/s = 1 ---> qrs + prs + pqs + pqr = pqrs
	int left = q * r * s + p * r * s + p * q * s + p * q * r;
	int right = p * q * r * s;
	return (left == right);
}

int main() {
	int count{ 0 };
	int p, q, r = 0, s = 0;
	for (p = 2; p <= 4; p++) {
		int q_max = static_cast<int>(caculate1(p));
		for (q = p; q <= q_max; q++) {
			int r_max = static_cast<int>(caculate2(p, q));
			for (r = q; r <= r_max; r++) {
				double remaining = 1.0 - 1.0 / p - 1.0 / q - 1.0 / r;
				if (remaining < 1e-9) {//if remaining is negative or too small,skip
					continue;
				}
				else {
					double s_exact = 1.0 / remaining;
					int s_candidate1 = ceil(s_exact);
					if (s_candidate1 >= r && check_formula(p,q,r,s_candidate1)) {
						count++;
						s = s_candidate1;
						std::cout << "solution: (" << p << ", " << q << ", " << r << ", " << s << ")" << std::endl;
					}
					int s_candidate2 = floor(s_exact);
					if (s_candidate2 >= r && check_formula(p, q, r, s_candidate2) && s_candidate1 != s_candidate2) {
						count++;
						s = s_candidate2;
						std::cout << "solution: (" << p << ", " << q << ", " << r << ", " << s << ")" << std::endl;
					}

				}
			}
		}
	}
	std::cout << count << '\t' << "integer solutions" << std::endl;
	return 0;
}
//我通过枚举pqr,然后计算出理论上的1/s = remaining；如果该值小于零或者过小，直接跳过再来，减少计算；
//同时如果通过，则计算理论上的s值，并且取其上下界依次校验(放大搜索空间)，防止遗漏；校验函数check_formula为了防止误差，将分式计算换为整数计算，0误差；
//这样减少了一重循环，同时大大提高精准度