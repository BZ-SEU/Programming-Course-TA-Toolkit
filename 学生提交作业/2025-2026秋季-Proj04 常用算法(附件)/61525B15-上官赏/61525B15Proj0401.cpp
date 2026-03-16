//计算反素数
#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <fstream>

int main() {
	using namespace std;

	const int n = 1000;
	int prime[n];
	vector<int> nagprime;
	//file output preparation
	ofstream output;
	output.open("res.txt");
	output << n << " 以内的可逆素数记录如下: " << endl;

	//list prime numbers(use space for time)
	for (int i = 1; i <= n; i++) {
		prime[i - 1] = i;
	}
	//start to fine prime numbers
	prime[0] = 0;
	for (int j = 1; j < n; j++) {
		for (int k = j + 1; k < n; k++) {
			if (prime[j] != 0 && !(prime[k] % prime[j])) {//if the mod == 0 - true
				prime[k] = 0;
			}
		}
	}
	//find the nagative prime numbers
	int num, tnum;
	for (int x = 0; x < n; x++) {//check all the prime nums one by one (loop)
		if (!(prime[x])) {//if the element == 0 - true
			continue;
		}
		else {//the element != 0
			cout << setw(4);
			output << setw(4);
			num = prime[x];
			tnum = num;
			int digit = 0;
			//now get the digit of the number
			while (digit <= 3) {
				if (tnum >= 10) {
					digit++;
					tnum /= 10;
					continue;
				}
				else break;
			}
			//now to get the nagative prime nums
			tnum = num;
			int sum = 0;
			for (int count = 0; count <= digit; count++) {
				int z = tnum % 10;
				tnum /= 10;
				sum += z * static_cast<int>(pow(10, digit - count));
			}
			bool is_nag{ 0 };
			for (int y = 0; y <= 999; y++) {
				if (prime[y] == 0) {
					continue;
				}
				else if (prime[y] == sum) {
					is_nag = 1;
					break;
				}
			}
			if (is_nag) {
				nagprime.push_back(num);
				cout << setw(6) << num;//screen output
				output << setw(6) << num;//file output
			}
		}
	}
	cout << endl;
	output << endl;
	//screen output
	cout << "经计算, 在" << n << "内的正整数中可逆素数的个数为: " << nagprime.size() << endl;
	cout << "已经将结果储存在默认路径下，文档名为 res.txt" << endl;
	//2.file output
	output << "经计算, 在" << n << "内的正整数中可逆素数的个数为: " << nagprime.size() << endl;
	output.close();
	return 0;
}