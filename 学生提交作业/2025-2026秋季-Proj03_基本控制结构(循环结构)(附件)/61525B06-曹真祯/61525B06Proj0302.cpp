#include <iostream>
using namespace std;

int main(){
	char ch;
	cout << "请输入一个字母：";
	cin >> ch;

	if (ch >= 'a' && ch <= 'z') {    //大小写字母转换
		ch = ch - 32;
	}
	if (ch < 'A' || ch>'Z') {    //判断输入
		cout << "输入错误！";
		return 1;
	}
	int n = ch - 'A' + 1;
	for (int i = 1; i <= n; ++i) {     //上半部分（含中间一行）
		for (int j = 1; j <= 2 * (n - i); ++j) {    //字母前空格
			cout << " ";
		}
        char currentchar1 = 'A' + i - 1;
        for (int j = 1; j <= i; ++j) {    //各行间字母依次增加
            cout << currentchar1;
            if (j < i) {    //字母间空格
                cout << "   "; 
            }
        }
        cout << endl;
    }
    for (int i = n - 1; i >= 1; --i) {    //下半部分（不含中间一行）
        for (int j = 1; j <= 2 * (n - i); ++j) {    //字母前空格
            cout << " ";
        }
        char currentchar2 = 'A' + i - 1;
        for (int j = 1; j <= i; ++j) {    //各行间字母依次减少
            cout << currentchar2;
            if (j < i) {
                cout << "   ";    //字母间空格
            }
        }
        cout << endl;
    }
    return 0;
}