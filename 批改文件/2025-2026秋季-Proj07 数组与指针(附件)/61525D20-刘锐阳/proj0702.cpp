// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
void bubblesort(int* arr, int size) {
	for (int i = 0; i < size - 1; i++) {
		bool isSorted = true;  
		for (int j = 0; j < size - 1 - i; j++) {
			if (arr[j] > arr[j + 1]) { 
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
				isSorted = false;  
			}
		}
		if (isSorted) break; 
	}
}
double median(int* arr, int size) {
	bubblesort(arr, size);
	if (size % 2 == 1) {
		return arr[((size-1) / 2)];
	}
	if (size %2== 0) {
		return (arr[(size / 2)] + arr[(size / 2) - 1]) / 2.0;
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
	for (int y = 0; y < size_y; y++) {
		for (int x = 0; x < size_x; x++) {
			int neighbor[9];
			int count = 0;
			for (int dy = -1; dy <= 1; dy++) {
				for (int dx = -1; dx <= 1; dx++) {
					// 计算邻域像素的实际坐标
					int ny = y + dy;  // 邻域行坐标
					int nx = x + dx;  // 邻域列坐标
					if (ny >= 0 && ny < size_y && nx >= 0 && nx < size_x) {
						// 一维数组存储二维图像：image[y][x] = image[y*size_x + x]
						neighbor[count++] = image[ny * size_x + nx];
					}
				}
			}
			result[y * size_x + x] = static_cast<int>(median(neighbor, count));
		}
		// Your Code
	}

}
void printImage(int* image, int size_x, int size_y) {
	for (int y = 0; y < size_y; y++) {
		for (int x = 0; x < size_x; x++) {
			std::cout << std::setw(4) << image[y * size_x + x];
		}
		std::cout << std::endl;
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
	int* image1D = new int[SIZE * SIZE];
	for (int y = 0; y < SIZE; y++) {
		for (int x = 0; x < SIZE; x++) {
			image1D[y * SIZE + x] = image[y][x];
		}
	}
	// 执行中值滤波
	medianFilter(image1D, result, SIZE, SIZE);

	// 输出原始图像
	std::cout << "Image:\n";
	printImage(image1D, SIZE, SIZE);


	// 输出处理结果
	std::cout << "\nResult:\n";
	printImage(result, SIZE, SIZE);

	// 其它必要处理
	delete[] image1D;
	delete[] result;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。
	   //可以这样定义：void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);
	   调用时，写medianFilter(image,result,size_x,size_y)即可
	   我认为二维数组效果好，因为更加直观，容易理解，不需要在脑海中进行转换
	   同时直接用image[y][x]访问即可，较为方便，代码可读性高



*******************************************/