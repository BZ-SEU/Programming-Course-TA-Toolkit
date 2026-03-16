 //中值滤波

#include <iostream>
#include <iomanip>
#include<cmath>
const int SIZE = 20;			// 图像由 20*20 像素组成
void swap(int& a, int& b) {
	int temp = a;
	a = b;
	b = temp;
}
// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int size, int* arr) {
	for (int i = 0;i < size-1;i++) {
		for (int j = 0;j < size-i-1;j++) {
			if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
		}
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
	int c = 0, r = 0;
	for (int i = 0;i < size_x * size_y;i++) {
		c = i % size_x;
		r = i / size_x;
		bool top = false, bottom = false, left = false, right = false;
		switch (c) {
		case 1: left = true; break;
		case SIZE: right = true;break;
		default:break;
		}
		switch (r) {
		case 0: top = true;break;
		case SIZE - 1: bottom = true;break;
		default:break;
		}
		int m = r - 1,n = r + 1,p = c - 1,q = c + 1;
		if (top) m = r;
		else if (bottom) n = r;
		if (left)p = c;
		else if (right) q = c;
		int square_size = (q - p + 1) * (n - m + 1);
		int* pointer = new int[square_size] {};
		int x = 0;
		for (int j = m;j <= n;j++) {
			for (int k = p;k <= q;k++) {
				pointer[x] = image[j * SIZE + k];
				x++;
			}
		}
		int result1 = median(square_size, pointer);
		result[i] = result1;
		delete[] pointer;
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
	medianFilter((int*)image, result, SIZE, SIZE);

	//输出图像
	std::cout << "Image:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(4) << image[i][j];
		}
		std::cout << std::endl;
	}

	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(4) << result[i * SIZE + j];
		}
		std::cout << std::endl;
	}


	// 其它必要处理
	delete[]result;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。
	   medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);
       medianFilter(image, result, SIZE, SIZE);无需类型转换
	   我认为上一种方式更好，因为它能随意定义数组的大小，具有普遍性；而二维数组要求框定具体范围，或者大开小用（麻烦）


*******************************************/