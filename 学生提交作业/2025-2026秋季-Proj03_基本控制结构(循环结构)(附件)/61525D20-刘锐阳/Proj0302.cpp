#include<iostream>
using namespace std;
int main() {
	char ch;
	cout << "请输入一个字母：";
	cin >> ch;
	if (ch >= 'a' && ch <= 'z') {
		ch = ch - 32;//进行大小字母的转换，利用了ASCII码
	}
	int n= ch - 'A' + 1;
	//打印上半部分字母
	for (int i = 0; i < n; i++) {//不同的行数
		for(int k=0;k<n-i-1;k++){//打印每一行的内容
			cout << " ";
		}
		char currentchar = 'A' + i;//每次循环，分别进行一次被打印字母的递增
		for (int j = 0; j<=i; j++) {
			cout <<currentchar<< " ";//打印空格，以此符合题目输出样式
		}
		cout << endl;
	}
	//打印下半部分字母
	for (int i = n - 2; i >= 0; i--) {//不同的行数
		for (int k = 0; k < n - i - 1; k++) {//打印每一行的内容
			cout << " ";
		}
		char currentchar = 'A' + i;//递增字母
		for (int j = 0; j <= i; j++) {
			cout << currentchar << " ";//打印空格
		}
		cout << endl;

	}
	return 0;

}