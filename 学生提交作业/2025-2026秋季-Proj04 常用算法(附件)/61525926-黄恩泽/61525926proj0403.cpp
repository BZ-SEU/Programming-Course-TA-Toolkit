#include <iostream>
#include <cmath>
using namespace std;

int main() {
	double p, q, r, s, a, b, c;
	int count = 0;
	for (p = 2; p <= 4; p++) {
		a = 3 * p / (p - 1);
		if (p - 1 == 0)
			continue;
		for (q = p; q <= a; q++) {
			b = 2 * p * q / (p * q - p - q);
			if (p * q - q - p == 0)
				continue;
			for (r = q; r <= b; r++) {
				s = p * q * r / (p * q * r - p * q - p * r - r * q);
				if (p * q * r - p * q - p * r - r * q == 0)
					continue;
				c = round(s);
				if (s <= 0) {
					continue;
				}
				else {
					if (c == s) {
						count++;
						cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
					}
					else
						continue;
				}

			}
		}
	}
	if (count != 0)
		cout << count << " integer solutions" << endl;

	return 0;
}

//用已知条件设置四个数的初始值，同时注意