using namespace std;
#include<iostream>;
void printPascalTriangle(int triangle[][5], int numRows)
{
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
    for (int i = 0;i<numRows; i++) {
        for (int j = 0;j<=i; j++) {
            std::cout << triangle[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int main() {
    const int numRows = 5;//问题：不能在函数中定义数组，其大小不是常量，该在主函数中确定
    int triangle[numRows][numRows];
    printPascalTriangle(triangle, numRows);
    return 0;

}