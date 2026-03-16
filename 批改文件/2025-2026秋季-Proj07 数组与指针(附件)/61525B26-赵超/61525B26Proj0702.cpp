// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++)//冒泡排序
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr[size / 2];
}


//中值滤波函数
//  medianFilter
//  @brief                 中值滤波
//  @param image           存储滤波前图像
//  @param result          存储结果图像
//  @param size_x,size_y   表示二维图像的大小
//
void medianFilter(int* image, int* result, int size_x, int size_y)
{
    for (int i = 0; i < size_x; i++)
    {
        for (int j = 0; j < size_y; j++)
        {
            int index = 0;

            // 四个角点处理
            if (i == 0 && j == 0) // 左上角
            {
                int sort[4] = {
                    image[i * size_y + j],
                    image[i * size_y + (j + 1)],
                    image[(i + 1) * size_y + j],
                    image[(i + 1) * size_y + (j + 1)]
                };
                result[i * size_y + j] = median(sort, 4);
            }
            else if (i == 0 && j == size_y - 1) // 右上角
            {
                int sort[4] = {
                    image[i * size_y + j],
                    image[i * size_y + (j - 1)],
                    image[(i + 1) * size_y + j],
                    image[(i + 1) * size_y + (j - 1)]
                };
                result[i * size_y + j] = median(sort, 4);
            }
            else if (i == size_x - 1 && j == 0) // 左下角
            {
                int sort[4] = {
                    image[i * size_y + j],
                    image[i * size_y + (j + 1)],
                    image[(i - 1) * size_y + j],
                    image[(i - 1) * size_y + (j + 1)]
                };
                result[i * size_y + j] = median(sort, 4);
            }
            else if (i == size_x - 1 && j == size_y - 1) // 右下角
            {
                int sort[4] = {
                    image[i * size_y + j],
                    image[i * size_y + (j - 1)],
                    image[(i - 1) * size_y + j],
                    image[(i - 1) * size_y + (j - 1)]
                };
                result[i * size_y + j] = median(sort, 4);
            }
            // 四个边缘处理
            else if (i == 0) // 上边缘（不含角点）
            {
                int sort[6] = {
                    image[i * size_y + (j - 1)],
                    image[i * size_y + j],
                    image[i * size_y + (j + 1)],
                    image[(i + 1) * size_y + (j - 1)],
                    image[(i + 1) * size_y + j],
                    image[(i + 1) * size_y + (j + 1)]
                };
                result[i * size_y + j] = median(sort, 6);
            }
            else if (i == size_x - 1) // 下边缘（不含角点）
            {
                int sort[6] = {
                    image[(i - 1) * size_y + (j - 1)],
                    image[(i - 1) * size_y + j],
                    image[(i - 1) * size_y + (j + 1)],
                    image[i * size_y + (j - 1)],
                    image[i * size_y + j],
                    image[i * size_y + (j + 1)]
                };
                result[i * size_y + j] = median(sort, 6);
            }
            else if (j == 0) // 左边缘（不含角点）
            {
                int sort[6] = {
                    image[(i - 1) * size_y + j],
                    image[(i - 1) * size_y + (j + 1)],
                    image[i * size_y + j],
                    image[i * size_y + (j + 1)],
                    image[(i + 1) * size_y + j],
                    image[(i + 1) * size_y + (j + 1)]
                };
                result[i * size_y + j] = median(sort, 6);
            }
            else if (j == size_y - 1) // 右边缘（不含角点）
            {
                int sort[6] = {
                    image[(i - 1) * size_y + (j - 1)],
                    image[(i - 1) * size_y + j],
                    image[i * size_y + (j - 1)],
                    image[i * size_y + j],
                    image[(i + 1) * size_y + (j - 1)],
                    image[(i + 1) * size_y + j]
                };
                result[i * size_y + j] = median(sort, 6);
            }
            else // 内部像素
            {
                int sort[9];
                index = 0;
                for (int m = -1; m <= 1; m++)
                {
                    for (int n = -1; n <= 1; n++)
                    {
                        sort[index++] = image[(i + m) * size_y + (j + n)];
                    }
                }
                result[i * size_y + j] = median(sort, 9);
            }
        }
    }
}

int main()
{
    int image[SIZE][SIZE] =						// 存储原始图像
    {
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

    // 创建动态一维数组result，存储检测结果图像
    int* result = new int[SIZE * SIZE] {};

    // 执行中值滤波
    medianFilter(&image[0][0], result, SIZE, SIZE);

    // 输出原始图像
    std::cout << "Image:\n";
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            std::cout << image[i][j] << "  ";
        }
        std::cout << std::endl;
    }


    // 输出处理结果
    std::cout << "\nResult:\n";
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            std::cout << result[i * SIZE + j] << "  ";
        }
        std::cout << std::endl;
    }

    //其它必要处理

    delete[] result;
    return 0;
}


///******************************************
//简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
//	   函数原型应该如何定义？main函数中如何调用该函数？
//	   你认为哪种实现方案更好？简述理由。
//     void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);
//     medianFilter(image,result[][SIZE],SIZE,SIZE);
//     一维数组好;
//     能够更好适应数组大小变化;
//*******************************************/