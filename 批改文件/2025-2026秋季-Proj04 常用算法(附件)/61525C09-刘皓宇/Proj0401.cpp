#include<iostream>
#include<fstream>
#include<cmath>
using namespace std;
int main() {
	int count = 0;
	ofstream outFile("res.txt");
	if (!outFile) {
		cout << "无法打开文件 res.txt" << endl;
		return 1;
	}
	cout << "1000以内的可逆素数：" << endl;
	outFile << "1000以内的可逆素数：" << endl;
	for (int i = 2; i < 1000; i++) {
		bool isPrime = true;
		if (i < 2) {
			isPrime = false;
		}
		else if (i == 2) {
			isPrime = true;
		}
		else if (i % 2 == 0) {
			isPrime = false;
		}
		else {
			for (int j = 3; j < sqrt(i); j += 2) {	//？ 条件错误：j <= sqrt(i)
				if (i % j == 0) {
					isPrime = false;
					break;
				}
			}
		}
		if (isPrime) {
			int num = i;
			int t = 0;
			while (num > 0) {
				t = t * 10 + num % 10;
				num = num / 10;
			}
			bool istPrime = true;
			if (t< 2) {
				istPrime = false;
			}
			else if (t ==2) {
				istPrime = true;
			}
			else if (t % 2 == 0) {
				istPrime = false;
			}
			else {
				for (int j = 3; j <= sqrt(t); j = j + 2) {
					if (t % j == 0) {
						istPrime = false;
						break;
					}
				}
			}
			if (istPrime) {
				cout << i << "\t";
				outFile << i << "\t";
				count++;
				if (count % 8 == 0) {
					cout << endl;
					outFile << endl;
				}
			}
		}
	}
	if (count % 8!= 0) {
		cout << "可逆素数个数：" << count << endl;
		outFile << "可逆素数个数：" << count << endl;
	}
	outFile.close();
	cout << "结果已保存到文件res.txt中" << endl;
	return 0;
}