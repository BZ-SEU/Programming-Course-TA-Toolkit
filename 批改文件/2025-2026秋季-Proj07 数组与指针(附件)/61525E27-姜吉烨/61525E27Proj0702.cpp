// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int arr[], int size) {
	for (int i = 0; i < size; i++) {
		for (int j = i + 1; j < size; j++) {
			if (arr[j] < arr[i]) {
				int temp = arr[j]; arr[j] = arr[i]; arr[i] = temp;		//？ 可优化，减少“移动”
			}
		}
	}
	if (size % 2 == 0)return (arr[(size / 2) - 1] + arr[size / 2]) / 2;
	else return arr[(size / 2) ];

}


//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/
void medianFilter(int *image, int *result, int size_x, int size_y)
{
	// Your Code
	for (int i = 0; i < size_x; i++) {
		for (int j = 0; j < size_y; j++) {
			int arr[9];
			int count = 0;
			for (int di = -1; di <= 1; di++) {
				for (int dj = -1; dj <= 1; dj++) {
					int ni = i + di;
					int nj = j + dj;
					if (ni >= 0 && nj >= 0 && ni < size_x && nj < size_y) {
						arr[count] = image[ni * size_y + nj];
						count++;
					}
				}
			}
			result[i * size_y + j] = median(arr, count);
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
1、函数的原型可以修改为：
   void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y);
2、main函数中的调用形式：
   int result[SIZE][SIZE];
   medianFilter(image, result, SIZE, SIZE);
3. 一维数组方案更好的理由：
   灵活性更高：不依赖固定列数，适用于任意大小的图像
*******************************************/