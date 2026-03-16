// 中值滤波
#include<iostream>
#include<iomanip>
using namespace std;
const int SIZE = 20;			// 图像由 20*20 像素组成

void myswap(int arr[], int a, int b)
{	
	arr[a] = arr[b];				//？错
	int temp = arr[a];
	arr[b] = temp;
}
// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int arr[], int size)
{
	bool isSwap = false;
	for (int i = 0; i <= size / 2; i++) { //只需冒泡一半即可
		isSwap = false;
		for (int j = 0; j < size - i - 1; j++)
		{
			if (arr[j] > arr[j + 1])
			{
				myswap(arr, j, j + 1);
				isSwap = true;
			}
		}
		if (!isSwap) break;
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
void medianFilter(int* image, int* result, int size_x, int size_y)
{
	// Your Code
	for (int i = 0; i < size_x; i++)
	{
		for (int j = 0; j < size_y; j++)
		{
			int arr[9], count = 0;
			/*arr[count++] = image[i * size_y + j];
			if (i > 0 && j > 0) arr[count++] = image[(i - 1) * size_y + (j - 1)];
			if (i > 0) arr[count++] = image[(i - 1) * size_y + j];
			if (j > 0) arr[count++] = image[i * size_y + j + 1];
			if (i < size_x - 1 && j < size_y - 1) arr[count++] = image[(i + 1) * size_y + (j + 1)];
			if (i < size_x - 1)  arr[count++] = image[(i + 1) * size_y + j];
			if (j < size_y - 1)  arr[count++] = image[i * size_y + (j + 1)];
			if (i > 0 && j < size_y - 1) arr[count++] = image[(i - 1) * size_y + (j + 1)];
			if (j > 0 && i < size_x - 1) arr[count++] = image[(i + 1) * size_y + (j - 1)];*/
			for (int di = -1; di <= 1; ++di) {
				for (int dj = -1; dj <= 1; ++dj) {
					if (i + di >= 0 && i + di < size_y && j + dj >= 0 && j + dj < size_x) {
						arr[count++] = image[(i + di) * size_y + (j + dj)];
					}
				}
			}

			result[i * size_x + j] = median(arr, count);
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
	medianFilter(&image[0][0], result, SIZE, SIZE);

	// 输出原始图像
	cout << "Image:\n";
	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++)
		{
			cout << left << setw(4) << image[i][j] << " ";
		}
		cout << endl;
	}
	// 输出处理结果
	cout << "\nResult:\n";
	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++)
		{
			cout << left << setw(4) << result[i * SIZE + j] << " ";
		}
		cout << endl;
	}

	// 其它必要处理
	delete[] result;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。
	   函数改为void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y)
	   调用medianFilter(image, result, SIZE, SIZE)
	   整体差不多，二维形式表达更方便，不用i*列数+j形式，更直观一点，但没有采用new 不能动态分配空间

*******************************************/