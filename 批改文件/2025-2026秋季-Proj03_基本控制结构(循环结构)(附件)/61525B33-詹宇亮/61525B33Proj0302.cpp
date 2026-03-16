//打印图形
#include<iostream>
using namespace std;

int main() {
	char ch = 'A';//初始化
	cout << "请输入中间行的英文字母:";
	cin >> ch;
	//1.将字母统一转成大写
	if (ch >= 'a' && ch <= 'z') {
		ch = ch - 32;//利用ASCII码运算完成转化
	}
	if (ch < 'A' || ch >'z') {
		cout << "请输入英文字母!" << endl;//进行输入检查
		return 1;
	}
	int n = ch - 'A' + 1;//求出中间一行的字母个数作为循环边界

	//2.实现各行间字母依次递增(递减)

	//(1)打印上半部分图形
	for (int i = 0; i <= n - 1; i++) {
		char s = 'A' + i;
		//通过变量i将字母和个数联系起来，构建循环体
		//初始值取到最小，i++形成递增

		//打印空格
		for (int j = 0; j <= n - i; j++) {
			cout << " ";
		}
		//控制打印字母个数
		for (int k = 0; k <= i; k++) {
			cout << s << " ";
		}
		cout << endl;//每行循环结束才开始换行
	}

	//(2)打印下半部分图形
	for (int i = n - 2; i >= 0; i--) {
		char s = 'A' + i;
		//初始值取到最大，i--形成递减
		
		//打印空格
		for (int j = 0; j <= n - i; j++) {
			cout << " ";
		}
		//控制打印字母个数
		for (int k = 0; k <= i; k++) {
			cout << s << " ";
		}
		cout << endl;
	}
	return 0;
}