#include<iostream>
using namespace std;

int main() {
	char x;
	cout << "Please key in a letter:" << endl;
	cin >> x;
	if (x > 96 && x < 123) {
		x = x - 32;
	}//大小写转换
	else if (x < 65 || x>90) {
		cout << "error";
		return 0;
	}

	int n;
	n = x - 64;
	int i, j;

	//递增
	for (j = 1; j <= n; ++j) {
		x = 64 + j;
		for (i = n - j + 1; i > 0; --i) {
			cout << ' ';//空格
		}
		for (i = j; i > 0; --i) {
			cout << x << ' ';
		}
		cout << endl;
	}
	//递减
	for (j = n - 1; j > 0; --j) {
		x = 64 + j;
		for (i = n - j + 1; i > 0; --i) {
			cout << ' ';
		}
		for (i = j; i > 0; --i) {
			cout << x << ' ';
		}
		cout << endl;
	}
}