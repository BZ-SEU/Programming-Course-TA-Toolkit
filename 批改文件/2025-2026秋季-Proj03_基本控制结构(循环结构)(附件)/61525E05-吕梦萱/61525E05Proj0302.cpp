//打印图形
#include<iostream>
#include<cctype>
#include<iomanip>

using namespace std;

int main() {
	char ch0, ch1, ch2 = 'A';
	int n = 0, i = 1;
	
	cout << "输入一个英文字母：";
	cin >> ch0;
	ch1 = toupper(ch0);//小写字母转换为大写字母
	int N = ch1 - 'A' + 1;

	//输出上半部分图形
	while (ch2 <= ch1+1) {
		cout << setw(2 * N - 2 * n);
		++n;
		for (i = 1; i <= n;++i) {
			cout << ch2 << "   ";
		}
		cout << endl;
		++ch2;

		//输出下半部分图形
		if (ch2 == ch1+1) {
			ch2 = ch2 - 2;
			while (ch2 >= 'A') {
				cout << setw(2 * n + 4 - 2 * N);
				int j = 1;
				++n;
				int n2 = 2 * N - n;
				for (j = 1; j <= n2; ++j) {
					cout << ch2 << "   ";
				}
				cout << endl;
				--ch2;
			}
			ch2 = ch1 + 2;
		}
	}
}

//2.(1)使用<cctype>函数转换大小写
//2.(2)字母用ASCII码存储，可通过对字母所对应整数进行加减实现字母增加减小