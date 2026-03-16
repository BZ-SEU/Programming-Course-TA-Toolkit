#include <iostream> 
using namespace std;

void printPascalTriangle(int numRows){
	int triangle[10][10];
	if (numRows > 10) { 
		cout << "Error" << endl; 
		return;
	}
	// 初始化三角形数组 
	for (int i = 0; i < numRows; i++) {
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

//开始时int triangle[numRows][numRows]长度不确定，无法运行