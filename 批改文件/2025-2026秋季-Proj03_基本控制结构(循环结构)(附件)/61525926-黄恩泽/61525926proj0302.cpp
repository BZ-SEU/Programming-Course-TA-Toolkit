#include <iostream>
using namespace std;

int main() {
	char r, t, c;
	int i, n, j;
	cout << "请输入一个字母：";
	cin >> r;

	//用toupper函数实现字母转换为大写
	//小写则用tolower
	t = toupper(r);
	n = t - 'A' + 1;
	if (n <= 0 or n >= 27)
		cout << "无效输入";
	else {
		int l = 2 * n - 1;
		//打印上半部分（含中间行）
		for (i = 1; i <= n; i++) {
			for (j = 1; j <= n - i ; j++) {
				cout << "  ";
			}
			//用  'A'+i-1  来实现字母递增
			c = 'A' + i - 1;
			for (j = 1; j <= i; j++) {
				cout << c;
				if (j < i) {
					cout << "   ";
				}
			}
			cout << "\n";
		}
		//打印下半部分
		for (i = 1; i <= n - 1; i++) {
			for (j = 1; j <= i; j++) {
				cout << "  ";
			}
			//再用   'D'-i   来实现字母的递减
			c = t - i;
			for (j = 1; j <= n - i; j++) {
				cout << c;
				if (j < n - i) {
					cout << "   ";
				}
			}
			cout << "\n";
		}
	}

	return 0;
}