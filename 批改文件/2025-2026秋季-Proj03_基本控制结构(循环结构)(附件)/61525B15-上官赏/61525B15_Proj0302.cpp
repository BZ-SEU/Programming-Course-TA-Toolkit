//奇妙的字符组合
#include <iostream>
#include <cctype>//使用这个库里的toupper函数将输入全部转为大写
#include <iomanip>//用setw()控制间隔

using namespace std;

int main() {
	char character, capc;
	cout << "请输入生成截止字符(超过一个将以第一个为准): ";
	character = getchar();//只用getchar,不用getline,防止输入多个字母,如DE	(如果多输入要不要清理缓存？
	capc = toupper(static_cast<unsigned char>(character));//用unsigned防止未定义行为,同时输入全部转为大写
	char clist[] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K' ,'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z' };//全！0~25
	int i = 0;//全局变量i,用于记录输入所在位置
	for (; i <= 25; i++) {//用数组+循环1找到输入所在位置i
		if (capc == clist[i])	break;
	}
	for (int j = 0; j <= i; j++) {//正向输出
		for (int count = j + 1; count > 0; count--) {
			if (count == j + 1) {//每行首个要多打i-j个空格，如输入D(i=3),输出A要打3倍空格
				cout << setw((i - j) * 2) << clist[j];
			}
			else {//非首个字母，正常打四个空格
				cout << setw(4) << clist[j];
			}
		}
		cout << endl;
	}
	for (int j = i - 1; j >= 0; j--) {//反向输出,这里j=i-1防止重复输出
		for (int count = j + 1; count > 0; count--) {
			if (count == j + 1) {//每行首个要多打i-j个空格，如输入D(i=3),输出A要打3倍空格
				cout << setw((i - j) * 2) << clist[j];
			}
			else {//非首个字母，正常打四个空格
				cout << setw(4) << clist[j];
			}
		}
		cout << endl;
	}
	return 0;
}