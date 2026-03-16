#include <iostream>
using namespace std;

void printPascalTriangle(int numRows)
{
    int triangle[numRows][numRows];
    // 初始化三角形数组
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) { // 修正原代码j++笔误
            if (j == 0 || j == i) {
                triangle[i][j] = 1; // (1) 边界元素赋值为1
            }
            else {
                triangle[i][j] = triangle[i-1][j-1] + triangle[i-1][j]; // (2) 非边界元素为上一行相邻两数之和
            }
        }
    }
    // 输出杨辉三角
    for (int i = 0; i < numRows; i++) { // (3) 遍历行
        for (int j = 0; j <= i; j++) { // (4) 遍历每行的列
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