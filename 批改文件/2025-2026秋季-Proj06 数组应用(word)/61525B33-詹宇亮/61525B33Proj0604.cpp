#include<iostream>

void printPascalTriangle(int numRows)
{
	/*int triangle[numRows][numRows];*/ //问题: 数组大小必须提前确定
	//初始化三角形数组
	const int max = 50;
	int triangle[max][max];//解决方案: 大开小用
	for (int i = 0; i < numRows; i++) {
		for (int j = 0; j <= i; j++) {
			if (j == 0 || j == i) {
				//______(1)______;
				triangle[i][j] = 1;
			}
			else {
				//______(2)______;
				triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
			}
		}
	}
	//输出杨辉三角
	/*for(_____(3)_____;i++)*/
	for (int i = 0; i < numRows; i++) {
		/*for(_____(4)_____;i++)*/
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