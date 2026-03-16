//求1000以内的可逆素数，并输出在屏幕和文件中
#include<iostream>
#include<fstream>
#include<iomanip>
using namespace std;
int main() {
	ofstream outfile("res.txt");
	int count = 0;
	cout << "1000以内的可逆素数有：" << endl;
	outfile<< "1000以内的可逆素数有：" << endl;
	for (int i = 2; i < 1000; i++) {
		bool isPrime = true;
		if (i < 2) {
			isPrime = false;
		}
		else {
			for (int j = 2; j * j <= i; j++) {
				if (i % j == 0) {
					isPrime = false;
					break;
				}
			}
		}
		if (isPrime == true) {
			int num = i;
			int reserved = 0;
			while (num > 0) {
				reserved = reserved * 10 + num % 10;
				num /= 10;
			}
			bool isPrimeReserved = true;
			if (i < 2) {
				isPrimeReserved = false;
			}
			else {
				for (int j = 2; j * j <= i; j++) {
					if (i % j == 0) {
						isPrimeReserved = false;
						break;
					}
				}
			}
			if (isPrimeReserved == true) {
				cout << setw(6)<<i;
				outfile <<setw (6)<<i;
				count++;
				if (count % 10 == 0) {
					cout << endl;
				}
			}
		}
	}
	cout << endl;
	cout << "1000以内的可逆素数的总个数为" << count << endl;
	outfile << "1000以内的可逆素数的总个数为" << count << endl;
	outfile.close();
	return 0;
}
