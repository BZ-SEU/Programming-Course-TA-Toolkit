// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

using namespace std;
// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
double median(int arr[], int size,int sum)//sum是溢出范围的个数
{
	for (int i = 0; i < size - 1; i++)
	{
		for (int j = 0; j < size - 1 - i; j++)
		{
			if (arr[j] <= arr[j + 1])
			{
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}
	if ((size-sum) % 2 == 0)
		return (arr[(size-sum) / 2] + arr[(size-sum) / 2 -1])*1.0 / 2;
	else
		return arr[(size-sum) / 2];//size-sum值为奇数时只有一种可能就是sum=0，故而可以直接不考虑sum值
}

int getxy(int arr[], int x, int y)
{
	if (x < 0 || x >= SIZE || y < 0 || y >= SIZE )
		return -1;
	else
		return arr[x * SIZE + y];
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
	for (int x = 0; x < size_x; x++)
	{
		for (int y = 0; y < size_y; y++)
		{
			int i = 0;
			int temp[9];
			for (int x1 = -1; x1 < 2; x1++)
			{
				for (int y1 = -1; y1 < 2; y1++)
				{
					temp[i] = getxy(image, x + x1, y + y1);
					i++;
				}
			}
			int sum = 0;
			for (int i = 0; i < 9; i++)
			{
				if (temp[i] < 0)
					sum++;
			}
			result[x * SIZE + y] = median(temp, 9, sum);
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
	int* result = new int[SIZE * SIZE] {};

	// 执行中值滤波
	medianFilter(*image, result, SIZE, SIZE);

	// 输出原始图像
	std::cout << "Image:\n";
	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++)
		{
			cout <<left<<setw(4)<< image[i][j] <<setw(4);
		}
		cout << '\n';
	}

	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE*SIZE; i++)
	{
		cout << left<<result[i] <<setw(4);
		if ((i + 1) % SIZE == 0)
			cout << endl;
	}


	// 其它必要处理
	delete[]result;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。
定义：void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y)
调用：
int result[SIZE][SIZE]
medianFilter(image, result, SIZE, SIZE)

我认为二维数组更好，可以更为直观地看出x,y的取值和范围。

*******************************************/