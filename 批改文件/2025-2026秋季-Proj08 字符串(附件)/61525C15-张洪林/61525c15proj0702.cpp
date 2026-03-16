// 中值滤波
#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像大小 20*20 像素
// 自定义函数median：实现对一组长度为size的数组arr，求中位数
int median(int* arr, int size)
{
    // 先复制数组避免修改原数据
    int* temp = new int[size];
    for (int i = 0; i < size; i++) {
        temp[i] = arr[i];
    }

    // 冒泡排序（也可使用std::sort）
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (temp[j] > temp[j + 1]) {
                int t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }
// 计算中位数
    int midVal;
    if (size % 2 == 1) {
        // 奇数长度：取中间值
        midVal = temp[size / 2];
    }
    else {
        // 偶数长度：取中间两个数的平均值（也可任选其一，这里选下中位数）
        midVal = temp[size / 2]; // 也可改为 (temp[size/2 -1] + temp[size/2])/2
    }

    delete[] temp; // 释放临时数组
    return midVal;
}

// 中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储滤波后图像
 * @param size_x,size_y   表示二维图像的大小（宽、高）
**/
void medianFilter(int* image, int* result, int size_x, int size_y)
{
    // 滤波窗口大小 3x3
    const int WINDOW_SIZE = 3;
    const int HALF_WIN = WINDOW_SIZE / 2;
    const int WIN_TOTAL = WINDOW_SIZE * WINDOW_SIZE; 
    for (int y = 0; y < size_y; y++) {
        for (int x = 0; x < size_x; x++) {
            // 存储窗口内的像素值
            int window[WIN_TOTAL];
            int idx = 0;
            for (int dy = -HALF_WIN; dy <= HALF_WIN; dy++) {
                for (int dx = -HALF_WIN; dx <= HALF_WIN; dx++) {
                    // 边界处理：超出图像范围时取原像素值
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx < 0 || nx >= size_x || ny < 0 || ny >= size_y) {
                        window[idx++] = image[y * size_x + x];
                    }
                    else {
                        window[idx++] = image[ny * size_x + nx]; 
                    }
                }
            }
            // 计算窗口内的中位数，赋值给结果图像
            result[y * size_x + x] = median(window, WIN_TOTAL);
        }
    }
}

int main() {
    int image[SIZE][SIZE] = {
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,100,0,0,
        0,0,0,100,0,0,0,0,100,0,0,0,100,0,0,0,0,0,0,0,
        0,0,0,0,0,0,100,0,0,200,200,0,0,0,0,100,100,0,0,100,
        0,0,0,0,0,0,0,0,200,200,100,200,0,0,0,0,0,100,0,0,
        0,0,0,100,0,0,0,200,200,200,200,200,200,0,100,0,0,0,0,100,
        0,100,0,0,100,0,200,200,200,200,200,200,200,100,0,0,0,0,0,0,
        0,0,0,0,0,200,200,100,200,200,200,200,200,200,200,0,0,0,0,0,
        0,0,0,0,200,200,200,200,200,200,200,200,200,200,200,200,0,0,0,0,
        100,0,0,200,200,100,200,200,200,200,200,200,200,200,200,200,200,0,0,0,
        0,0,0,200,200,200,200,200,200,200,200,200,200,100,200,200,200,0,0,0,
        0,0,0,0,200,200,200,200,200,200,200,100,200,200,200,200,0,100,0,0,
        0,0,0,0,0,200,200,200,200,200,200,200,200,200,200,0,0,0,0,100,
        0,0,0,100,100,0,100,200,200,200,100,200,200,200,0,0,0,100,0,0,
        0,0,0,0,0,0,0,200,200,200,100,200,200,0,100,0,0,100,0,0,
        0,0,0,0,0,0,0,0,200,200,200,200,0,0,0,0,0,0,0,100,
        0,100,100,0,0,0,0,0,0,100,200,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,100,0,100,0,0,0,100,0,100,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,100,0,0,0,0,100,
        0,0,0,0,0,0,0,0,0,0,0,100,0,0,0,100,0,0,0,100,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,100,0,
    };

    // 动态一维数组result存储滤波后图像
    int* result = new int[SIZE * SIZE];
    // 执行中值滤波
    medianFilter((int*)image, result, SIZE, SIZE);
    // 输出原图像
    std::cout << "Image:\n";
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            std::cout << std::setw(4) << image[i][j]; // 占4个字符宽度，对齐输出
        }
        std::cout << std::endl;
    }
    // 输出滤波后图像
    std::cout << "\nResult:\n";
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            std::cout << std::setw(4) << result[i * SIZE + j];
        }
        std::cout << std::endl;
    }
    // 释放动态内存
    delete[] result;

    return 0;
}

/******************************************
问题回答：
1. 函数原型修改（二维数组形式）：
   函数原型定义：
   void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);

2. main函数中调用方式：
   medianFilter(image, result_arr, SIZE, SIZE);

3. 方案对比：
  一维数组方案：
通用性更强、适合动态内存分配，但是需要手动计算下标，可读性稍差。
  二维数组方案：
     下标访问直观，代码可读性更高，但灵活性差，无法适配动态尺寸的图像。
   综上，一维数组方案更好。理由：实际工程中图像尺寸往往不固定，一维数组通过动态分配可适配任意尺寸，
   且内存连续的特性更利于缓存命中，效率更高
*******************************************/