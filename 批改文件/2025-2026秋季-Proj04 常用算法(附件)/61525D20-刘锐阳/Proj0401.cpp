#include<iostream>
#include<cmath>
#include<iomanip>
#include<fstream>
using namespace std;
bool isPrime(int num) {
	if (num <= 1) return false;
	if (num == 2) return true;
	if (num % 2 == 0 && num != 2)return false;

	for (int i = 3; i <= sqrt(num); i=i+2) {
		if (num % i == 0)return false;
	}
	return true;//判断一个数字是否为素数
}
int main() {
	const int n = 1000;
	int sum = 0;
	int count = 0;
	int primes[1000];
	for (int i = 1; i <= n; i++) {
		if (isPrime(i)) {
			sum = 0;
			int m = i;
			while (m > 0) {
				int digit = m % 10;
				sum = sum * 10 + digit;
				m = m / 10;
			}
			if (isPrime(sum)) {
				primes[count++] = sum;//判断可逆数是不是素数，并把他存入数组当中
			}
		}
	}
	for (int i = 0; i < count - 1; i++) {
		for (int j = 0; j < count - 1 - i; j++) {
			if (primes[j] > primes[j + 1]) {
				int QAQ = primes[j];
				primes[j] = primes[j + 1];
				primes[j + 1] = QAQ;//从小到大排列数组中的元素（QAQ作业太难了）
			}
		}
	}//开始编辑文件相关代码
	ofstream ofile("res.txt");
	if (!ofile) {
		cout << "文件创建失败！" << endl;
		return 1;
	}

	int linecount = 0;
	for (int j = 0; j < count; j++) {
		if (primes[j] < 100) {
			cout << left << setw(8) << primes[j];
			ofile << left << setw(8) << primes[j];
		}else{
			cout << setw(8) << primes[j];//设定间距，进行格式化输出
			ofile << setw(8) << primes[j];
		}
		linecount++;
		if (linecount == 10) {
			cout << endl;//每行输出10个数据
			ofile << endl;
			linecount = 0;
		}
	}
				
	if (linecount != 0) {
		cout << endl;
		ofile << endl;
	}
	cout << "共有" << count << "个可逆素数" << endl;
	ofile<<"共有"<<count << "个可逆素数" << endl;

	ofile.close();
	cout << "保存成功" << endl;
	return 0;
}
