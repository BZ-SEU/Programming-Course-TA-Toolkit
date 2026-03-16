// 中值滤波
#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code


void sort(int* arr, int size) {
	for (int i = 0; i < size - 1; i++) {
		for (int j = 0; j <size - 1 - i; j++) {
			if (arr[j] >arr[j + 1]) {                     //利用冒泡排序实现升序
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}

}
int median(int *arr,int size) {
	sort(arr, size);
	return arr[size/2];                        //返回中位数
}
//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/
void medianFilter(int* image, int* result, int size_x, int size_y)
{     //遍历每个元素
	for (int i = 0; i < size_y; ++i) {
		for (int j = 0; j < size_x; j++) {
			int neighbor[9];//存储相邻的像素值
			int count = 0;
			for (int dy = -1; dy <= 1; ++dy) {
				for (int dx = -1; dx <= 1; ++dx) {
					//相邻元素坐标
					int x = j + dx;
					int y = i + dy;
					if (x >= 0 && x < size_x && y >= 0 && y < size_y) {
						neighbor[count++] = image[y * size_x + x];
					}
				}
			}
			result[i * size_x + j] = median(neighbor, count);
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
	medianFilter((int*)image, result, SIZE, SIZE);

	// 输出原始图像
	std::cout << "Image:\n";
	for (int i = 0; i < SIZE; ++i) {
		for (int j = 0; j < SIZE; ++j) {
			std::cout << std::setw(4) << image[i][j];
		}std::cout << std::endl;
	}


	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE; ++i) {
		for (int j = 0; j < SIZE; ++j) {
			std::cout << std::setw(4) << result[i * SIZE + j];
		}std::cout << std::endl;
	}

	// 其它必要处理
	delete[] result;
	result = nullptr;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。
1.  二维数组形式的函数原型定义：
void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);
2.  main函数中的调用方式：先定义再调用
    int result_2d[SIZE][SIZE] = {0};
	medianFilter(image, result_2d, SIZE, SIZE);
3.  实现方案优劣分析：
  原方案更好
  理由：二维数组列数固定，拓展性差，动态一维指针数组更灵活，可以适配各种尺寸的图像，实用性更高
  且用new/delete来管理内存更具有可控性，堆区容量大，适合大尺寸图像
*******************************************/