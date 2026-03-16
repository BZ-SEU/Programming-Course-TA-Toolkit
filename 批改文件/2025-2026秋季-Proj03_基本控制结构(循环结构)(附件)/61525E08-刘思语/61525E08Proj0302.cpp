#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	int i, j;
	char ch1;
	cout << "";
	cin >> ch1;
	int ascii = ch1;
	if (ascii >= 97 && ascii <= 122) {
		ascii = ascii - 32;
		ch1 = ascii;//通过ASCII小写转大写
	}
	int n = ch1 - 'A' + 1;
	for (i = 0; i <n; i++) {
		char ch = 'A' + i;
		for (int j = 0; j < n - 1-i ; j++) {
			cout << "  ";
		}
		for (j = 0; j <= i; j++) {
			cout << ch;
			if (j < i)cout << "   ";
		}//递增
		cout << endl;
	}
	for (int i = n - 2; i >= 0; i--) {
		char cha = 'A' + i;
		for (int j = 0; j < n - 1-i ; j++) {
			cout << "  ";
		}
		for (int j = 0; j <= i; j++) {
			cout << cha;
			if (j < i)cout << "   ";
		}//递减
		cout << endl;
	}
	return 0;
}