//杨辉三角
#include <iostream>
#include<vector>//修改：使用动态数组
void printPascalTriangle(int numRows)
{
	std::vector<std::vector<int>>triangle(numRows);//使用动态数组初始化
	// 初始化三角形数组
	for (int i = 0; i < numRows; i++) {
		triangle[i].resize(i + 1);//每行数字个数为i+1
		for (int j = 0; j <= i; j++) {
			if (j == 0 || j == i) {
				triangle[i][j] = 1;
			}
			else {
				triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
			}
		}
	}
	// 输出杨辉三角
	for (int i = 0; i < numRows; i++) {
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
//问题：原代码printPascalTriangle函数中初始化二维数组时使用的numRows不是常量
//修改的部分在注释中体现