// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
int median(int * arr, int size)
{
	// 对传入的 arr 排序
	for (int i = 0; i < size - 1; i++) {			//? 冒泡排序可优化，增加bswap，最少可一趟完成
		for (int j = 0; j < size - i - 1; j++) {
			if (arr[j] > arr[j + 1]) {
				int tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
		}
	}
	// 对于偶数个对象，返回中间两个值的平均值
	if (size % 2 == 0) return (arr[size / 2] + arr[size / 2 - 1]) / 2;		//？ 不合题意
	// 对于奇数个对象，返回中间的值
	return arr[size / 2];
}

// 中值滤波函数 medianFilter
/**   
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/
void medianFilter(int* image, int* result, int size_x, int size_y)
{
	for (int i = 0; i < size_y; i++)
	{
		for (int j = 0; j < size_x; j++)
		{
			int partImage[9];
			int count = 0;
			
			// 遍历图像中的每个像素
		
			// 遍历3x3邻域
			for (int m = -1; m <= 1; m++) {
				for (int n = -1; n <= 1; n++) {
					int row = i + m;
					int col = j + n;

					// 检查边界条件
					if (row >= 0 && row < size_y && col >= 0 && col < size_x) {
						partImage[count++] = image[row * size_x + col];
					}
				}
			}
			result[i * size_x + j] = median(partImage, count);
		}
	}
}

int main() {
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
	int* result = new int[SIZE * SIZE];

	// 执行中值滤波
	medianFilter(*image, result, SIZE, SIZE);

	// 输出原始图像
	std::cout << "Image:\n";
	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++) std::cout << std::setw(4) <<image[i][j];

		std::cout << std::endl;
	}

	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++) std::cout << std::setw(4) << result[i * SIZE + j];

		std::cout << std::endl;
	}

	// 其它必要处理
	delete[] result;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。

函数原型应该定义为：
void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);

在 main 函数中应该这样调用：
medianFilter(image, result, SIZE, SIZE);

我认为一维数组的实现方案更好，理由是可以处理动态大小的图像，不需要在编译时知道 SIZE。

*******************************************/