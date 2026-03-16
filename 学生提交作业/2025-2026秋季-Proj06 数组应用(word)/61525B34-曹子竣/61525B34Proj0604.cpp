#include <iostream>
void printPascalTriangle(int numRows)
{
    int triangle [5][5];
    // 初始化三角形数组
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                // (1) 边界元素赋值为1
                triangle[i][j] = 1;
            }
            else {
                // (2) 中间元素为上一行相邻两数之和
                triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
            }
        }
    }
    // 输出杨辉三角
    for (int i = 0; i < numRows; i++) { // (3) 遍历行的循环条件
        for (int j = 0; j <= i; j++) { // (4) 遍历列的循环条件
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