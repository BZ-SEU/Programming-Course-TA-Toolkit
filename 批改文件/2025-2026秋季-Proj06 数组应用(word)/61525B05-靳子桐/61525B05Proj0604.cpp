#include <iostream> 

void printPascalTriangle(int numRows)
{
   // int triangle[numRows][numRows];//这行报错，故询问ai
    const int MAX_ROWS = 20;
    int triangle[MAX_ROWS][MAX_ROWS];
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                triangle[i][j]=1;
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
//问题：1.int triangle[numRows][numRows]在cpp标准中非法，修改为固定大小数组；
//