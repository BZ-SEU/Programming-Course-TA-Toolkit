#include <iostream>
// 宏定义最大行数
#define MAX_ROWS 10 

using namespace std;

void printPascalTriangle(int numRows)
{
    // 改用静态数组
    int triangle[MAX_ROWS][MAX_ROWS];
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

    for (int i = 0; i < numRows; i++) { 
        for (int j = 0; j <= i; j++) { 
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