#include <iostream> 

void printPascalTriangle(int numRows)
{
    int triangle[numRows][numRows];
    // 初始化三角形数组 
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                triangle[i][j]=1;
            }
            else {
                triangle[i][j]= triangle[i-1][j-1]+ triangle[i-1][j];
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
    int numRows = 5;
    printPascalTriangle(numRows);
    return 0;
}
//还存在numRows不是常量，并且生成的杨辉三角可视性不强，不能准确看出下一行与上一行的关系
/*修改：
* #include <iostream> 

void printPascalTriangle(int numRows)
{
    int triangle[numRows][numRows];
    // 初始化三角形数组 
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                triangle[i][j]=1;
            }
            else {
                triangle[i][j]= triangle[i-1][j-1]+ triangle[i-1][j];
            }
        }
    }
    // 输出杨辉三角 
    for (int i = 0;i<numRows; i++) {
        for (int j = 0;j<=i; j++) {
            if(j==1){
                for(int n=0;n<numRows-i;n++){
                    std::cout<<"  ";
                }
            }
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
*/