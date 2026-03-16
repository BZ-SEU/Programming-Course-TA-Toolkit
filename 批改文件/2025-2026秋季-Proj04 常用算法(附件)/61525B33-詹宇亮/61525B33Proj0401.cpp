#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

//利用函数简化代码表达，确保逻辑清晰性和代码可读性

//判断一个数是否为素数(采用bool类型函数)
bool isPrime(int num) {
	if (num <= 1) return false;
	if (num == 2) return true;
	if (num % 2 == 0) return false;
	for (int i = 3; i <= sqrt(num); i += 2) {
		if (num % i == 0) return false;
	}
	return true;
}

// 求一个数的反序数
int reverseNum(int num) {
	int rev = 0;
	while (num > 0) {
		rev = rev * 10 + num % 10;
		num /= 10;
	}
	return rev;
}

//主函数
int main() {
	int count = 0;
	ofstream ofile("res.txt");

	// 检查文件是否成功打开
	if (!ofile.is_open()) {
		cerr << "无法打开文件！" << endl;
		return 1;
	}

	// 遍历1000以内的数
	const int n = 1000;
	for (int i = 2; i < n; ++i) {		//？ 可以除去2以外的偶数，算法效率更好
		if (isPrime(i)) {
			int rev = reverseNum(i);
			if (isPrime(rev)) {

				//防止重复求解
				if (rev > i) {
					cout << i << " 和 " << rev << " 是可逆素数" << endl;
					ofile << i << " 和 " << rev << " 是可逆素数" << endl;
					count += 2;
				}
				else if (rev == i) {
					cout << i << " 是可逆素数（回文素数）" << endl;
					ofile << i << " 是可逆素数（回文素数）" << endl;
					count += 1;
				}
			}
		}
	}

	// 输出总个数
	cout << n << " 以内可逆素数的总个数为：" << count << endl;
	ofile << n << " 以内可逆素数的总个数为：" << count << endl;

	ofile.close();
	return 0;
}