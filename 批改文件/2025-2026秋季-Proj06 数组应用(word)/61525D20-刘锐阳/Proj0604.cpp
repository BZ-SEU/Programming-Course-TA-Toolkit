#include<iostream>
using namespace std;
const int max_row = 100;
void printpascaltriangle(int numrows) {
	int triangle[max_row][max_row] = { 0 };
	for (int i = 0; i < numrows; i++) {
		for (int j = 0; j <= i; j++) {
			if (j == 0 || j == i) {
				triangle[i][j] = 1;
			}
			else {
				triangle[i][j] = triangle[i - 1][j] + triangle[i - 1][j - 1];
			}
		}
	}
	for (int i = 0; i < numrows; i++) {
		for (int j = 0; j <= i; j++) {
			cout << triangle[i][j] << "  ";
		}
		cout << endl;
	}
}
int main() {
	int numrows = 5;
	printpascaltriangle(numrows);
	return 0;
}
//程序出现的问题：源代码编译出错，未知量numrows不能作为数组的长度。
//因此我设定了一个长度的上限值为max_raw，保证了程序能够正常进行。
//其他的问题，如可以控制输出的行数，再main函数中增加一个询问行数的句子。
//输出格式不符合惯常习惯，解决办法是使得输出居中对齐，更加美观。
//还可以考虑用动态数组，这样可以灵活控制数组的大小，防止空间的浪费。
