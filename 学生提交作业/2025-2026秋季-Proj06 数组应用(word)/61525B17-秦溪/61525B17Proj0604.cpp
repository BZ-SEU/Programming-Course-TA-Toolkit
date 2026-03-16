#include <iostream>
using namespace std; // 补充该语句，简化cout/endl的使用

void printPascalTriangle(int numRows)
{
    int triangle[numRows][numRows];
    // 初始化三角形数组
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                triangle[i][j] = 1; // (1) 边界元素赋值为1
            }
            else {
                triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j]; // (2) 非边界元素为上一行相邻两数之和
            }
        }
    }
    // 输出杨辉三角
    for (int i = 0; i < numRows; i++) { // (3) 遍历行
        for (int j = 0; j <= i; j++) { // (4) 遍历列（每行仅输出到第i列）
            cout << triangle[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    int numRows = 5;
    printPascalTriangle(numRows);
    return 0;
}

//numRows不是常量，会触发报错；第六行改为void printPascalTriangle(int numRows)