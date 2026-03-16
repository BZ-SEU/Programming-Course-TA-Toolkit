// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
int median(int* arr, int size) {
	for (int i = 0; i < size - 1; i++)
	{
		bool isswapped = false;
		for (int j = 0; j < size - 1 - i; j++) 
		{
			if (arr[j] > arr[j + 1]) {
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
				isswapped = true;
			}
		}
		if (!isswapped) break;
	}
	return arr[size / 2];
}


//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/

void medianFilter(int *image, int* result, int size_x, int size_y)
{
	// Your Code
	int arr[9]{};
	int count = 0;
	for(int x=0;x< size_x;x++)
		for (int y = 0; y < size_y; y++) 
		{
			for(int i=-1;i<=1;i++)
				for (int j = -1; j <= 1; j++)
				{
					if ((x + i) > 0 && (y + j) > 0 && (x + i) < size_x && (y + j) < size_y)
						arr[(i + 1) * 3 + j + 1] = *(image + (x + i) * size_x + y + j);
					else {
						continue;
						count++;
					}
				}
			result[x * size_x + y] = median(arr+count,9-count);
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
	medianFilter(&image[0][0], result, SIZE, SIZE);
	// 输出原始图像
	std::cout << "Image:\n";
	for (int x = 0; x < SIZE; x++)
	{
		for (int y = 0; y < SIZE; y++)
			std::cout << image[x][y]<<" ";
		std::cout << std::endl;
	}
		
	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int x = 0; x < SIZE; x++)
	{
		for (int y = 0; y < SIZE; y++)
			std::cout << result[x*SIZE+y] << " ";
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
1.函数原型定义
void medianFilter(int (*image)[SIZE], int **result, int size_x, int size_y);
2.调用
	int** result = new int*[SIZE];
	medianFilter(image, result1, SIZE, SIZE);

我认为用原来的一维数组方案好，因为一维数组在内存中连续存储，访问效率高；并且代码更简洁
*******************************************/