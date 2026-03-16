// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int size, int arr[])
{
	for (int i = 0; i < size - 1; i++) {
		for (int j = 0; j < size - 1 - i; j++) 
		{
			if (arr[j] > arr[j + 1]) 
			{
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}
	if (size % 2 == 0)
		return (1.0*(arr[size / 2 - 1] + arr[size / 2])/2);
	else
		return arr[size / 2];
}


//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/
void medianFilter(int* image, int* result, int size_x, int size_y)
{
	// Your Code
	for (int y = 0;y < size_y;y++)
	{
		for (int x = 0; x < size_x; x++)
		{
			if ((y == 0 && x == 0 )|| (x == size_x - 1&&y== size_y-1)|| (x == size_x - 1 && y == 0)|| (x == 0 && y == size_y - 1))
			{
				int arr[4];
				int k = 0;
				for (int dy = -1;dy <= 1;dy++)//dy为y的变化量
				{
					for (int dx = -1;dx <= 1;dx++)
					{
						if((dy+y)>=0&&(dx+x)>=0&&(dy+y<size_y) && (dx + x) < size_x)
						{
							arr[k] = image[(dx + x) * size_x + dy + y];
							k++;
						}
					}
				}
				result[x * size_x + y] = median(4, arr);
			}
			else if(y==0||x==0||y== size_y - 1||x== size_x - 1)
			{
				int arr[6];
				int k = 0;
				for (int dy = -1;dy <= 1;dy++)//dy为y的变化量
				{
					for (int dx = -1;dx <= 1;dx++)
					{
						if ((dy + y) >= 0 && (dx + x) >= 0 && (dy + y < size_y) && (dx + x) < size_x)
						{
							arr[k] = image[(dx + x) * size_x + dy + y];
							k++;
						}
					}
				}
				result[x * size_x + y] = median(6, arr);
			}
			else
			{
				int arr[9];
				int k = 0;
				for (int dy = -1;dy <= 1;dy++)//dy为y的变化量
				{
					for (int dx = -1;dx <= 1;dx++)
					{
						arr[k]= image[(dx + x) * size_x + dy + y];
						k++;
					}
				}
				result[x * size_x + y] = median(9, arr);
			}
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
	int*result=new int[SIZE*SIZE];

	// 执行中值滤波
	medianFilter(&image[0][0], result, SIZE, SIZE);

	// 输出原始图像
	std::cout << "Image:\n";
	for (int i = 0;i < SIZE ;i++) {
		for (int j = 0;j < SIZE;j++) {
			std::cout << std::setw(4) << image[i][j];
		}
		std::cout << "\n";
	}
	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0;i < SIZE ;i++) {
		for (int j = 0;j < SIZE;j++) {
			std::cout << std::setw(4) << result[i*SIZE+j];
		}
		std::cout << "\n";
	}

	// 其它必要处理
	delete[] result;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。

	   使用二维指针：void medianFilter(int** image, int** result, int size_x, int size_y);
	   void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);更好
	   调用时：medianFilter((int**)image, (int**)result, SIZE, SIZE);
	   原代码更好，转化为指针数组时会产生错误


*******************************************/