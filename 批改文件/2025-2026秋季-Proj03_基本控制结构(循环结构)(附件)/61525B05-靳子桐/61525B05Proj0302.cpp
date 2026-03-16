#include<iostream>
using namespace std;

int main(){
	char ch;
	cin >> ch;

	if (ch >= 'a' && ch <= 'z') {
		ch = ch - 32;   //通过ASCII码进行大小写转换
	}
	int n = ch - 'A' + 1;     //找到字母个数
	for (int i = 0; i < n; i++) {    
		int space = n - 1 - i;    //最前面的空格 调整格式
		for (int j = 0; j < space; j++) {
			cout << " ";
		}
		for (int j = 0; j <= i; j++) {
			cout << (char)('A' + i);  //字母递增，A加i，其中i在大循环中每次加1
			if (j < i) {           
				cout << " ";   //字母间空格
			}
		}
		cout << endl;
	}

	for (int i = n - 2; i >= 0; i--) {
		int space = n - i - 1;
		for (int j = 0; j < space; j++) {
			cout << " ";
		}
		for (int j = 0; j <= i; j++) {
			cout << (char)('A' + i); //字母递减，A加i，其中i在大循环中每次减1
			if (j < i) {
				cout << " ";
			}
		}
		cout << endl;
	}
	return 0;
}