#include <iostream>

void printPascalTriangle(int numRows) {
    int triangle[numRows][numRows];
    // 初始化三角形数组
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                triangle[i][j] = 1; // (1) 每行的第一个和最后一个元素为1
            }
            else {
                triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j]; // (2) 其余元素为上方两元素之和
            }
        }
    }
    // 输出杨辉三角
    for (int i = 0; i < numRows; i++) { // (3) 遍历每一行
        for (int j = 0; j <= i; j++) { // (4) 遍历当前行的每一列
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
