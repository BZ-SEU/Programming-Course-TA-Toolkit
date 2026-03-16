#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	int a;
	char b;
	cout << "请输入一个英文字母（不区分大小写）：" << endl;
	cin >> b;
	a = static_cast<int>(b);//转为ascll码
	if (a >= 97)
		a = a - 32;//大小写转换
	int c = a - 64;

	for (int l = 0; l < c; l++) {
		cout << setw(2 * (c - l)) << " ";
		for (int i = 0; i <= l; i++) {
			cout << setw(4) << static_cast<char>(65 + l);
		}

		cout << '\n';
	}
	for (int l = c-1 ; l > 0; l--) {
		cout << setw(2 * (1+c-l)) << " ";
		for (int i = l; i > 0; i--) {
			cout << setw(4) << static_cast<char>(64 + l);
		}
		cout << '\n';
	}
}