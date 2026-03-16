#include <iostream>
using namespace std;

void printPascalTriangle(int numRows) {
    int triangle[numRows][numRows];

    // 初始化杨辉三角
    for (int i = 0; i < numRows; ++i) {
        for (int j = 0; j <= i; ++j) 
            if (j == 0 || j == i) {
                triangle[i][j] = 1;
            }
            else {
                triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
            }
        }
    // 这边多写了一个{，导致语法错误

    // 输出杨辉三角
    for(int i = 0; i < numRows;i++){
        for (int j = 0; j <= i;j++) {
            cout << triangle[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    int numRows = 5; // 生成5行
    printPascalTriangle(numRows);
    return 0;
}
//C++ 中不支持 
// “变长数组”int triangle[numRows][numRows]; 在 C++ 标准中是不合法的（C++ 不支持 “运行时确定大小的数组”
// 第8行的for没有给出输入格式 相当于未声明函数 所以无法正常运行