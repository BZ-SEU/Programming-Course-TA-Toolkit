//可逆素数
#include<iostream>
#include<cmath>
#include<fstream>
using namespace std;

int main() {
	ofstream ofile("res.txt");
	if (!ofile) {
		cout << "文件打开失败\n";
		return 1;
	}

	int s1[1000];
	int m;
	for (m = 0; m < 1000; ++m) {
		s1[m] = m + 1;
	}//s1取遍1-1000
	s1[0] = 0;
	int i, j;
	for (i = 1; i <= 1000; ++i) {
		for (j = 2; j <= sqrt(i); ++j) {
			if (i % j == 0) {
				s1[i - 1] = 0;
				break;
			}
		}
	}//s1中只剩素数
	int sum{ 0 }, x;
	for (m = 0; m < 1000; ++m) {
		if (s1[m] != 0) {//取素数
			if (s1[m] < 10) {
				sum += 1;
				cout << s1[m] << '\t';
				ofile << s1[m] << '\t';
			}//1-9
			else if (s1[m] < 100) {
				x = (s1[m] % 10) * 10 + s1[m] / 10;
				for (i = 0; i < 1000; ++i) {
					if (x == s1[i]) {
						sum += 1;
						cout << s1[i] << '\t';
						ofile << s1[m] << '\t';
					}//反序数也是素数
				}
			}//10-99
			else if (s1[m] < 1000) {
				x = (s1[m] % 10) * 100 + ((s1[m] / 10) % 10) * 10 + (s1[m] / 100);
				for (i = 0; i < 1000; ++i) {
					if (x == s1[i]) {
						sum += 1;
						cout << s1[i] << '\t';
						ofile << s1[m] << '\t';
					}//反序数也是素数
				}
			}//100-999
		}
	}
	cout << '\n' << sum;
	ofile << '\n' << sum;
}