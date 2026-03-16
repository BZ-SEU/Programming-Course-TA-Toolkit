// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

const int SELECT_PIX = 3;		// 选取多大的邻域进行滤波(新加功能)

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int* arr, size_t size) {
	//选择排序
	for (int i = 0; i < size; i++) {
		for (int j = i; j < size; j++) {
			if (arr[j] < arr[i]) {
				int temp = arr[j];
				arr[j] = arr[i];
				arr[i] = temp;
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
	int num = 0;//计算出来的元素个数(存result用
	// Your Code
	//嘿这函数还只接受一个指针,不修改声明的情况下直接传二维数组传不进来,qswl
	for (int y = 0; y < size_y; y++) {
		for (int x = 0; x < size_x; x++) {
			int arr[9];
			int count = 0;

			// 收集3x3邻域内的有效像素
			for (int dy = -1; dy <= 1; dy++) {
				for (int dx = -1; dx <= 1; dx++) {
					int ny = y + dy;
					int nx = x + dx;

					// 检查是否在图像范围内
					if (ny >= 0 && ny < size_y && nx >= 0 && nx < size_x) {
						arr[count++] = image[ny * size_x + nx];
					}
				}
			}
			result[num++] = median(arr, count);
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
	int* result = nullptr;
	result = new int[SIZE * SIZE];
	if (!result) {
		std::cout << "内存分配错误!";
		exit(1);
	}
	// 执行中值滤波
	medianFilter(&image[0][0], result, SIZE, SIZE);


	// 输出原始图像
	std::cout << "Image:\n";
	for (int y = 0; y < SIZE; y++) {
		for (int x = 0; x < SIZE; x++) {
			std::cout << std::setw(6) << image[y][x];
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE * SIZE; i++) {
		if (!(i % SIZE) && i != 0) {
			std::cout << std::endl;
		}
		std::cout << std::setw(6) << result[i];
	}


	// 其它必要处理
	delete[] result;
	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。

定义可以用void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);
调用可以用medianFilter(image,result,size_x,size_y);

我认为第二种更加直观,更适合我

*******************************************/