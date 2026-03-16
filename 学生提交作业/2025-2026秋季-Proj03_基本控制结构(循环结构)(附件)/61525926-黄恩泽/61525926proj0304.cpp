#include <iostream>
#include <numeric>
using namespace std;

//求最大公因数的公式
unsigned long long gcd(unsigned long long a, unsigned long long b) {
	while (b != 0) {
		unsigned long long temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}
int main() {
	unsigned long long a = 2, b = 3, c = 1, d = 2, m = 0, n = 1, p, q, j, k;
	int i;
	for (i = 1; i <= 9; i++) {
		m = c * m + a * n;
		n = c * n;
		
		//保存初始值
		p = m;
		q = n;

		//求最大公因数并化简
		j = gcd(m, n);
		m = m / j;
		n = n / j;
		cout << m << "/" << n << "      ";
		n = q * d;;
		m = p * d + b * q;
		k = gcd(m, n);
		m = m / k;
		n = n / k;
		cout << m << "/" << n;
		a = a + b;
		b = b + a;
		c = c + d;
		d = d + c;
		cout << "\n";
	}

	return 0;
}