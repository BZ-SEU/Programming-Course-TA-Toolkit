//求1000以内的所有可逆素数并统计数目
#include<iostream>
#include<fstream>
#include<cmath>
using namespace std;

int main() {
	ofstream ofile("res.txt");
	ofile << "1000以内的可逆素数有：" << endl;
	int i = 0, num = 0, num2, n = 0;
	for (i = 2; i <= 1000; i++) {
		num = i;
		if (num / 10 == 0) {
			num2 = num;
		}
		else if (num / 100 == 0) {
			num2 = num / 10 + num % 10 * 10;
		}
		else if (num / 1000 == 0) {
			num2 = num / 100 + num % 100 / 10 * 10 + num % 10 * 100;
		}
		else {
			num2 = 1;
		}
		int k1 = (int)sqrt(num), k2 = (int)sqrt(num2), j = 2, k = 2;
		for (j = 2; j <= k1; j++) {
			if (num % j == 0) break;
		}
		if (j >= k1 + 1) {
			for (k = 2; k <= k2; k++) {
				if (num2 % k == 0) break;
			}
			if (k >= k2 + 1) {
				n++;
				ofile << num << endl;
			}
		}
	}
	ofile << "1000以内的可逆素数有" << n << "个";
	ofile.close();
}