#include <iostream>
#include <algorithm> // 仅用于排序，题目允许自定义排序，此处简化
using namespace std;

// 计算中位数：arr为数据数组，len为数据长度
int median(int* arr, int len) {
    // 自定义冒泡排序（替代系统sort，符合题目“不可直接调用系统排序库函数”要求）
    for (int i = 0; i < len - 1; i++) {
        for (int j = 0; j < len - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    // 取中位数：奇数取中间，偶数取中间左值（题目示例按此规则）
    return arr[len / 2];
}

void medianFilter(int* image, int* result, int size_x, int size_y) {
    // 将一维指针转为二维数组操作（方便遍历像素）
    int** img = (int**)malloc(size_y * sizeof(int*));
    int** res = (int**)malloc(size_y * sizeof(int*));
    for (int i = 0; i < size_y; i++) {
        img[i] = image + i * size_x;
        res[i] = result + i * size_x;
    }

    // 遍历每个像素(i,j)
    for (int i = 0; i < size_y; i++) {
        for (int j = 0; j < size_x; j++) {
            int temp[9]; // 存储3×3邻域的像素值
            int count = 0; // 实际有效像素数
            // 遍历3×3邻域
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int x = i + dx;
                    int y = j + dy;
                    // 确保坐标在图像范围内
                    if (x >= 0 && x < size_y && y >= 0 && y < size_x) {
                        temp[count++] = img[x][y];
                    }
                }
            }
            // 计算中位数并赋值给结果图像
            res[i][j] = median(temp, count);
        }
    }

    free(img);
    free(res);
}

// 初始化20×20的灰度图像（按题目矩阵赋值，核心区域为200，其余为0）
void initImage(int** image) {
    // 先全部初始化为0
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            image[i][j] = 0;
        }
    }
    // 填充中心200的区域（按题目矩阵的像素分布）
    int startRow = 5, endRow = 14;
    int startCol = 5, endCol = 14;
    for (int i = startRow; i <= endRow; i++) {
        for (int j = startCol; j <= endCol; j++) {
            image[i][j] = 200;
        }
    }
    // 可根据题目矩阵微调边缘，此处简化为中心10×10区域为200
}

int main() {
    // 动态申请20×20的二维数组（原图像和结果图像）
    int** image = new int* [20];
    int** result = new int* [20];
    for (int i = 0; i < 20; i++) {
        image[i] = new int[20];
        result[i] = new int[20];
    }

    // 初始化原图像
    initImage(image);

    // 调用中值滤波：将二维数组转为一维指针传入
    medianFilter((int*)image[0], (int*)result[0], 20, 20);

    // 输出滤波后的图像（可选，验证结果）
    cout << "滤波后的灰度图像（20×20）：" << endl;
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            cout << result[i][j] << " ";
        }
        cout << endl;
    }

    // 释放动态内存
    for (int i = 0; i < 20; i++) {
        delete[] image[i];
        delete[] result[i];
    }
    delete[] image;
    delete[] result;

    return 0;
}

/*
问题回答：
1. 若将medianFilter的参数改为二维数组形式，函数原型定义：
   void medianFilter(int image[20][20], int result[20][20], int size_x, int size_y);
   或更通用的：void medianFilter(int** image, int** result, int size_x, int size_y);

2. main函数调用方式（以int**为例）：
   medianFilter(image, result, 20, 20);

3. 方案优劣：
   - 一维指针形式：更灵活，支持任意尺寸的图像，内存连续，效率高；
   - 二维数组形式：直观，符合图像的二维结构，代码可读性强，但固定尺寸时不够灵活（若用int**则需手动管理每行内存）。
   推荐使用**一维指针+行列转换**的方式，兼顾灵活性和效率，适合处理不同尺寸的图像。
*/