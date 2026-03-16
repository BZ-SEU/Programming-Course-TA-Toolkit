#include <iostream> 

void printPascalTriangle(void)
{
    //修改numRows和函数定义
    const int numRows = 5;

    int triangle[numRows][numRows];
    // 初始化三角形数组 
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                //1
                triangle[i][j] = 1;
            }
            else {
                //2
                triangle[i][j] = triangle[i-1][j] + triangle[i - 1][j - 1];
            }
        }
    }
    // 输出杨辉三角 
    for (int i = 0;i < numRows; i++) {
        for (int j = 0;j <=i; j++) {
            std::cout << triangle[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int main() {
    //删去numRows,修改函数定义
    printPascalTriangle();
    return 0;
}