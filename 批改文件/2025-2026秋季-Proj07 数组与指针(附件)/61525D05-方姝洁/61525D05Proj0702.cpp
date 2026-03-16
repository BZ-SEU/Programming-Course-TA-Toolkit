// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int arr[], int size) {//对一个一维列表取中位数
	//BubbleSort升序排列
	bool bswap = true;
	for (int i = 1; i <= size - 1 && bswap; i++) {
		bswap = false;
		for (int j = 0; j <= size - i-1; j++) {
			if (arr[j] > arr[j + 1]) {
				bswap = true;
				int t = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = t;
			}
		}
	}
	//取中值
	if (size % 2 == 0) {//偶数项
		return (arr[size / 2] + arr[size / 2 - 1]) / 2;//可能是小数但是我就直接去尾了
	}
	if (size % 2 == 1) {//奇数项
		return arr[(size - 1) / 2];
	}
}



//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/
void medianFilter(int* image, int* result, int size_x, int size_y)//x为行数，y为列数
{
	// Your Code
	for (int i = 0; i < size_x; ++i) {
		for (int j = 0; j < size_y; ++j) {//图片里每个元素
			int surround[9];
			int count = 0;
			for (int x = -1; x <= 1; ++x) {
				for (int y = -1; y <= 1; ++y) {
					int X = i + x;
					int Y = j + y;
					if (X >= 0 && X < size_x && Y >= 0 && Y < size_y) {
						surround[count] = image[X*size_y+Y];
						count++;//每个元素周围合法元素个数
					}
				}
			}
			if (count < 0 || count > 9) continue;
			result[i*size_y+j]=median(surround, count);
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
			std::cout << image[i][j] << " ";
		}
		std::cout << std::endl;
	}

	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE; ++i) {
		for (int j = 0; j < SIZE; ++j) {
			std::cout << result[i*SIZE+j]<<" ";
		}
		std::cout << std::endl;
	}

	// 其它必要处理
	delete[]result;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，函数原型应该如何定义？
		void medianFilter(int image[][SIZE], int result[][SIZE], int height){};
		main函数中如何调用该函数？
		medianFilter(image, result, SIZE);
		你认为哪种实现方案更好？简述理由。
	   一维更好，因为他适应性更好，可以处理列数不同的图片，而二维只能处理列数固定为SIZE的图。
***************************/