//ASCLL码中大小写字母相差32
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
int main() {
	char ch;
	cout << "请输入一个英文字母：";
	cin >> ch;
	if (ch >= 'a' && ch <= 'z') {
		ch = ch - 32;//将小写字母转化为大写字母
	}char current;//当前要输出的字母
	int delta = ch - 'A';//计算差值，求上半部分行数

	for (int i = 1; i <= delta + 1; i++)//i为当前行序数
	{
		current = i - 1 + 'A';//利用循环实现字母的递增
		for (int j = 0; j < delta - i + 1; j++) {
			cout << " ";//输出当前行首字母前空格数
		}for (int k = 1; k <= i; k++) {
			cout << current << " ";
		}cout << endl;
	}
	for (int i1 = 1; i1 <= delta; i1++) //下半部分与上半部分同理
	{
		current = delta + 'A' - i1;
		for (int j1 = 0; j1 <= i1; j1++) {
			cout << " ";
		}for (int k1 = 1; k1 <= delta - i1 + 1; k1++) {
			cout << current << " ";
		}cout << endl;
	}


}