// 中值滤波

#include <iostream>
#include <iomanip>
#include<iomanip>
const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
int median(int arr[], int size) {
	int i=0, j, k, t;
	while (i < size - 1) {
		k = i;
		j = i + 1;
		while (j < size) {
			if (arr[j] < arr[k])
				k = j;
			j++;
		}
		if (i != k) {
			t = arr[i]; 
			arr[i] = arr[k]; 
			arr[k] = t;
		}
		i++;
	}
	if (size == 9)
		return arr[4];
	if (size == 6)
		return (arr[2] + arr[3]) / 2;
	if (size == 4)
		return (arr[1] + arr[2]) / 2;
}



//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/
void medianFilter(int* image, int* result, int size_x, int size_y, int x, int y)
{
	if (size_x == 3 && size_y == 3)
		result[SIZE * y+x] = median(image, 9);
	else if(size_x==2&&size_y==2)
		result[SIZE * y + x] = median(image, 4);
	else
		result[SIZE * y + x] = median(image, 6);
}

int main() {
	int image[SIZE][SIZE] =						// 存储原始图像
	{
		  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,100,  0,  0,
		  0,  0,  0,100,  0,  0,  0,  0,100,  0,  0,  0,100,  0,  0,  0,  0,  0,  0,  0,
		  0,  0,  0,  0,  0,  0,100,  0,  0,200,200,  0,  0,  0,  0,100,100,  0,  0,100,
		  0,  0,  0,  0,  0,  0,  0,  0,200,200,100,200,  0,  0,  0,  0,  0,100,  0,  0,
		  0,  0,  0,100,  0,  0,  0,200,200,200,200,200,200,  0,100,  0,  0,  0,  0,100,
		  0,100,  0,  0,100,  0,200,200,200,200,200,200,200,100,  0,  0,  0,  0,  0,  0,
		  0,  0,  0,  0,  0,200,200,100,200,200,200,200,200,200,200,  0,  0,  0,  0,  0,
		  0,  0,  0,  0,200,200,200,200,200,200,200,200,200,200,200,200,  0,  0,  0,  0,
		100,  0,  0,200,200,100,200,200,200,200,200,200,200,200,200,200,200,  0,  0,  0,
		  0,  0,  0,200,200,200,200,200,200,200,200,200,200,100,200,200,200,  0,  0,  0,
		  0,  0,  0,  0,200,200,200,200,200,200,200,100,200,200,200,200,  0,100,  0,  0,
		  0,  0,  0,  0,  0,200,200,200,200,200,200,200,200,200,200,  0,  0,  0,  0,100,
		  0,  0,  0,100,100,  0,100,200,200,200,100,200,200,200,  0,  0,  0,100,  0,  0,
		  0,  0,  0,  0,  0,  0,  0,200,200,200,100,200,200,  0,100,  0,  0,100,  0,  0,
		  0,  0,  0,  0,  0,  0,  0,  0,200,200,200,200,  0,  0,  0,  0,  0,  0,  0,100,
		  0,100,100,  0,  0,  0,  0,  0,  0,100,200,  0,  0,  0,  0,  0,  0,  0,  0,  0,
		  0,  0,  0,  0,  0,  0,  0,  0,100,  0,100,  0,  0,  0,100,  0,100,  0,  0,  0,
		  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,100,  0,  0,  0,  0,100,
		  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,100,  0,  0,  0,100,  0,  0,  0,100,
		  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,100,  0,
	};
	// 创建动态一维数组result，存储检测结果图像
	int* result = new int[SIZE * SIZE];

	// 执行中值滤波
	for (int y = 0; y < 20; y++) {
		for (int x = 0; x < 20; x++) {
			if (y != 0 && y != SIZE - 1 && x != 0 && x != SIZE - 1) {
				int* arr = new int[9] {
					image[y - 1][x - 1], image[y - 1][x], image[y - 1][x + 1],
						image[y][x - 1], image[y][x], image[y][x + 1],
						image[y + 1][x - 1], image[y + 1][x], image[y + 1][x + 1]
					};
				medianFilter(arr, result, 3, 3, x, y);
				delete[]  arr;
			}
			else if (x == 0 && y == 0) {
				int* arr = new int[4] {
					image[y][x], image[y][x + 1],
						image[y + 1][x], image[y + 1][x + 1]
					};
				medianFilter(arr, result, 2, 2, x, y);
				delete[]  arr;
			}
			else if (x == 0 && y == SIZE - 1) {
				int* arr = new int[4] {
					image[y - 1][x], image[y - 1][x + 1],
						image[y][x], image[y][x + 1]
					};
				medianFilter(arr, result, 2, 2, x, y);
				delete[]  arr;
			}
			else if (x == SIZE - 1 && y == SIZE - 1) {
				int* arr = new int[4] {
					image[y - 1][x - 1], image[y - 1][x],
						image[y][x - 1], image[y][x]
					};
				medianFilter(arr, result, 2, 2, x, y);
				delete[]  arr;
			}
			else if (x == SIZE - 1 && y == 0) {
				int* arr = new int[4] {
					image[y][x - 1], image[y][x],
						image[y + 1][x - 1], image[y + 1][x]
					};
				medianFilter(arr, result, 2, 2, x, y);
				delete[]  arr;
			}
			else if (y == 0) {
				int* arr = new int[6] {
					image[y][x - 1], image[y][x], image[y][x + 1],
						image[y + 1][x - 1], image[y + 1][x], image[y + 1][x + 1]
					};
				medianFilter(arr, result, 3, 2, x, y);
				delete[]  arr;
			}
			else if (y == SIZE - 1) {
				int* arr = new int[6] {
					image[y - 1][x - 1], image[y - 1][x], image[y - 1][x + 1],
						image[y][x - 1], image[y][x], image[y][x + 1],
					};
				medianFilter(arr, result, 3, 2, x, y);
				delete[]  arr;
			}
			else if (x == 0) {
				int* arr = new int[6] {
					image[y - 1][x], image[y - 1][x + 1],
						image[y][x], image[y][x + 1],
						image[y + 1][x], image[y + 1][x + 1]
					};
				medianFilter(arr, result, 2, 3, x, y);
				delete[]  arr;
			}
			else if (x == SIZE - 1) {
				int* arr = new int[6] {
					image[y - 1][x - 1], image[y - 1][x],
						image[y][x - 1], image[y][x],
						image[y + 1][x - 1], image[y + 1][x],
					};
				medianFilter(arr, result, 2, 3, x, y);
				delete[]  arr;
			}
		}
	}


	


	// 输出原始图像
	std::cout << "Image:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(3) << image[i][j]<<",";
		}
		std::cout << std::endl;
	}

	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(3) << result[i*SIZE+j] << ",";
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




*******************************************/