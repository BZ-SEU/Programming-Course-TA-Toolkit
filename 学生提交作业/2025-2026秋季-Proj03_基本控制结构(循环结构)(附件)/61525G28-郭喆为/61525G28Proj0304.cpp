#include<iostream>
#include<limits>
using namespace std;
long long gcd(long long a, long long b) {
	return b == 0 ? a : gcd(b, a % b);
}
int main() {
	int count = 0;
	long long sum1 = 0;//和的分子
	long long sum2 = 1;//和的分母
	long long a1 = 2, a2 = 1;//初始项的分子分母
	const long long LL_MAX = numeric_limits<long long>::max();
	const long long LL_MIN = numeric_limits<long long>::min();
	for (int i = 1; i <= 18; i++) {
		//sum1 / sum2 + a1 / a2 = (sum1 * a2 + sum2 * a1) / (sum2 * a2);
		bool overflow = false;
		if (sum1 > 0 && a2 > 0 && sum1 > LL_MAX / a2) { overflow = true; }
		if (sum2 > 0 && a1 > 0 && sum2 > LL_MAX / a1) { overflow = true; }//判断分子两个部分有无溢出
		long long c1 = sum1 * a2;
		long long c2 = sum2 * a1;//判断分子有无溢出
		if (c2 > LL_MAX - c1) { overflow = true; }
		if (overflow) {
			cout << "在第" << i << "项发生溢出";
			return 0;
		}
		long long newsum1 = c1+c2;//新的和的分子
		if (sum2 > LL_MAX / a2) { overflow = true; }
		if (overflow) {
			cout << "在第" << i << "项发生溢出";
			return 0;
		}
		long long newsum2 = sum2 * a2;//新的和的分母
		long long b = gcd(newsum1, newsum2);//约分
		long long simsum1 = newsum1 / b;//最简分子
		long long simsum2 = newsum2 / b;//最简分母
		cout << simsum1 << "/" << simsum2;
		count++;
		if (count % 2 == 0) {
			cout << endl;
		}
		else {
			cout << "\t\t";
		}
		long long nexta1 = a1 + a2;
		long long nexta2 = a1;
		a1 = nexta1;
		a2 = nexta2;//更新下一项的分子分母
		sum1 = simsum1;
		sum2 = simsum2;//更新和的分子分母
	}


}
