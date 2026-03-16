// 中值滤波

#include <iostream>
#include <iomanip>
using namespace std;
const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
//Your Code
int median(int* arr, int size) {
	for (int i = 0; i < size; i++) {
		for (int j = i + 1; j < size; j++) {
			if (arr[i] > arr[j]) {
				int temp = arr[i];
				arr[i] = arr[j];
				arr[j] = temp;
			}
		}
	}
	if(size % 2 == 0) {
		return (arr[size / 2 - 1] + arr[size / 2]) / 2;
	}
	else {
		return arr[size / 2];
	}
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
	for (int i = 0; i < size_y; i++) {
		for (int j = 0; j < size_x; j++) {
			int arr[9];
			int count = 0;
			for (int m = -1; m <= 1; m++) {
				for (int n = -1; n <= 1; n++) {
					int x = j + n;
					int y = i + m;
					if (x >= 0 && x < size_x && y >= 0 && y < size_y) {
						arr[count] = *(image + y * size_x + x);
//这个我是真不会啊wokwokwok，所以我就请神了：这边完全使用指针的方式来转二维数组的下标的，image是滤波前数组的首地址，然后指针再向后移动 y * size_x + x个长度，实现精准打击。
						count++;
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
	medianFilter(&image[0][0], result, SIZE, SIZE);//这里又是取二维数组首项地址然后就自动转为一维数组啦，牛哉牛哉。

	// 输出原始图像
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
	delete[] result;
	
	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。
	   如此定义：void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y)
	   main函数中调用方式：medianFilter(image, result, SIZE, SIZE);
	   我认为还是二维数组形式更好，因为我第一想法就是二维数组，然后发现定义一直报错，所以不得不请神。
	   这也说明二维数组形式更符合人的思维习惯。



*******************************************/