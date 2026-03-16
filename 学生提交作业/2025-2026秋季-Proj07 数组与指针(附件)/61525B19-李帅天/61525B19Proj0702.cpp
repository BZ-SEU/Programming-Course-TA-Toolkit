// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int arr[], int size) {
	int temp{ 0 };

	for (int i = 0; i < size; i++) {
		for (int j = 0; j < i; j++) {
			if (arr[i] < arr[j]) {
				temp = arr[i], arr[i] = arr[j], arr[j] = temp;
			}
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
	int arr[9]{ 0 };
	for (int x = 1; x < size_x; x++) {
		for (int y = 1; y < size_y; y++) {
			arr[0] = image[(y - 2) * size_y + x - 1], arr[1] = image[(y - 2) * size_y + x], arr[2] = image[(y - 2) * size_y + x + 1],
				arr[3] = image[(y - 1) * size_y + x - 1], arr[4] = image[(y - 1) * size_y + x], arr[5] = image[(y - 1) * size_y + x + 1],
				arr[6] = image[y * size_y + x - 1], arr[7] = image[y * size_y + x], arr[8] = image[y * size_y + x + 1];
			result[(y - 1) * size_y + x] = median(arr, 9);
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
	int* result = new int[SIZE * SIZE] {0};

	// 执行中值滤波
	medianFilter(*image, result, SIZE, SIZE);
	// 输出原始图像
	std::cout << "Image:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(5) << image[i][j];
		}
		std::cout << std::endl;
	}


	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(5) << result[i * SIZE + j];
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
函数原型  void medianFilter(int image[SIZE][SIZE],int result[SIZE][SIZE],int size_x,int size_y);
调用      medianFilter(image, result, SIZE, SIZE);

二维数组方案更好：可读性强，x、y的指向较为明确；不用再（j-1）*size+i 这样一维伪二维，导致指向的坐标不如二维明确。

在该Proj中，SIZE大小固定，用二维数组较好；若大小不固定，则动态数组灵活性、泛用性更强。


*******************************************/