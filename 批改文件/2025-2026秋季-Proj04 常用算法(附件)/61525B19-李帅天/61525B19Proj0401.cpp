#include <iostream>
#include<fstream>
#include <cmath>
#include<iomanip>
using namespace std;

bool prime(int n) {
	if (n < 2) return false;
	for (int i = 2; i <= sqrt(n); i++)
		if (n % i == 0) return false;
	return true;
}
int reverse(int n) {
	int r = 0;
	while (n > 0) {
		r = r * 10 + n % 10;
		n /= 10;
	}
	return r;
}
ofstream ofile("res.txt");			//? 不应定义全局量
int main() {
	int count = 0;
	for (int i = 2; i < 1000; i++) {	//？ 可出去2以外的偶数
		if (prime(i) && prime(reverse(i))) {
			cout << setw(5) << i << '\n';
			ofile << setw(5) << i << '\n';
			count++;
		}
	}
	cout << "总数: " << count << endl;
	ofile << "总数: " << count << endl;
	ofile.close();
}