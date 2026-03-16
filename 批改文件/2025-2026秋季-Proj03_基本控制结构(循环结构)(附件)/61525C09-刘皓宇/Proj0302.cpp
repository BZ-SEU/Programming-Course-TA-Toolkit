#include<iostream>
using namespace std;
int main() {
	char input;
	cout << "请输入一个大写字母或小写字母：";
	cin >> input;//1)使用topper函数将小写转换为对应大写
	char middleChar = toupper(input);
	int Rows = (middleChar - 'A') * 2 + 1;
	for (int i = 0; i <= middleChar - 'A'; i++) {
		for (int space = 0; space < middleChar - 'A' - i; space++) {
			cout << " ";
		}
		//2)通过‘A’+i实现字母先增加
		char currentChar = 'A' + i;
		for (int j = 0; j <= i; j++) {
			cout << currentChar << " ";
		}
		cout << endl;
	}
	for (int i = middleChar - 'A' - 1; i >= 0; i--) {
		for (int space = 0; space < middleChar - 'A' - i; space++) {
			cout << " ";
		}
		//2)通过新的‘A’+i实现从中间字母递减
		char currentChar = 'A' + i;
		for (int j = 0; j <= i; j++) {
			cout <<currentChar<< " ";
		}
		cout << endl;
	}
	return 0;
}
