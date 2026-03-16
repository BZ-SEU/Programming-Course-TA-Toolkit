#include<iostream>
#include<fstream>
#include<cmath>
#include<iomanip>
using namespace std;

//判断是否为素数的函数
bool funprime(int n) {
	if (n <= 1) return false;
	if (n == 2) return true;
	if (n % 2 == 0) return false;
	for (int i = 3; i <= sqrt(n); i += 2) {
		if (n % i == 0) return false;
	}
	return true;
}
//求反序数
int reversenum(int n) {
	int rnum = 0;
	while (n > 0) {
		rnum = rnum * 10 + n % 10;
		n /= 10;
	}
	return rnum;
}

int main() {
	ofstream ofile("res.txt");
	int count = 0;
	ofile << "1000以内所有的可逆素数是：" << endl;
	cout << "1000以内所有的可逆素数是：" << endl;

	for (int i = 2; i <= 1000; i++) {
		if (funprime(i)) {
			int rnum = reversenum(i);
			if (funprime(rnum)) {
				cout << setw(4) << i << " ";
				ofile << setw(4) << i << " ";
				count++;
				if (count % 8 == 0) {
					cout << endl;
					ofile << endl;
				}
			}
		}
	}
	cout << endl << "可逆素数个数为： " << count << endl;
	ofile << endl << "可逆素数个数为： " << count << endl;
	ofile.close();
	return 0;
}