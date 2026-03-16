#include <iostream>
//采用了固定最大数组的方法来使数组的大小为一个常量
const int MAX_ROWS = 20;
void printPascalTriangle(int numRows)
{
	//标准 C++ 要求栈上数组的大小必须是常量，而numRows是函数的运行时参数（变量）
	int triangle[MAX_ROWS][MAX_ROWS] = {0};
	// 初始化三角形数组
	for (int i = 0; i < numRows; i++) {
		for (int j = 0; j <= i; j++) {
			if (j == 0 || j == i) {
				//（1）
					triangle[i][j] = 1;
			}
			else {
				//（2）
				triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
			}
		}
	}
	// 输出杨辉三角
	//（3）
	for (int i = 0; i < numRows; i++) {
		//（4）
		for (int j = 0; j <= i; j++) {
			std::cout << triangle[i][j] << " ";
		}
		std::cout << std::endl;
	}
}
int main() {
	int numRows = 5;
	printPascalTriangle(numRows);
	return 0;
}