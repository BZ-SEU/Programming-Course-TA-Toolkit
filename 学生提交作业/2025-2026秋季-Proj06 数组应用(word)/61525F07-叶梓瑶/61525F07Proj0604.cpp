#include <iostream>

void printPascalTriangle(int triangle[][50],int numRows){
	// 初始化三角形数组
	for (int i = 0; i < numRows; i++) {
		for (int j = 0; j <= i; j++) {			if (j == 0 || j == i) {
				triangle[i][j]=1;
			}			else {
				triangle[i][j] = triangle[i-1][j-1]+ triangle[i - 1][j];
			}
		}	}
	// 输出杨辉三角
	for (int i = 0; i < numRows; i++) {
		for (int j = 0; j <= i; j++) {
			std::cout << triangle[i][j] << " ";		}
		std::cout << std::endl;	}
}
int main() {	int triangle[50][50];	int numRows = 5;
	printPascalTriangle(triangle, numRows);	return 0;
}
/*原程序存在的问题：
* 使用变量numRows作为数组长度
* 修改方案：
* 修改为固定大小的数组,设定最大行数,并将triangle[][50]作为函数参数
* 同时，在主函数中定义一个足够大的二维数组，用于存储杨辉三角
*/