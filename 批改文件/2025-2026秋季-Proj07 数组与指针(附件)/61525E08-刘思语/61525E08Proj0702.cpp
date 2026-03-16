// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int* arr, int size) {
	if (size % 2 == 0) {
		return((arr[size/2-1] + arr[size/2]) / 2);
	}
	else {
		return(arr[size/2]);
	}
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
	for (int i = 0; i <size_x; i++) {
		for (int j = 0; j <size_y ; j++) {
			int size{ 9 };
			bool x = true;
			if ((i == 0 || i == size_x - 1) && (j == 0 || j == size_y - 1)) {
				size = 4; x = false;
			}
			else if ((i == 0 || j == 0)&&x) {
				size = 6;
			}
			int* a = new int[size] {0};
			int m = 0;
			for (int di = -1; di <= 1; di++) {
				for (int dj = -1; dj <= 1; dj++) {
					int x = i + di;
					int y = j + dj;
					// 安全保护
					if (x >= 0 && x < size_x && y >= 0 && y < size_y) {
						if (m < size) {  
							a[m++] = image[x * size_y + y];
						}
					}
				}
			}
			for (int p = 0; p <size-1; p++) {			//！ 冒泡排序？算法待优化
				for (int q = 0; q < size-1- p; q++) {
					if (a[q] < a[q + 1]) {
						int t = a[q];
						a[q] = a[q + 1];
						a[q + 1] = t;
					}
				}
			}
			result[i*size_y+j] = median(a, size);
			delete[]a;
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
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(3) << image[i][j] << " ";
		}
		std::cout << std::endl;
	}

	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(3) << result[i * SIZE + j] << " ";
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
	   1.改为二维数组后的定义：medianFilter（int **image，int **result，size_x,size_y)
	   2.调用：(image已初始化)
	   int result[SIZE][SIZE]{0};
	   medianFilter(image,result,SIZE,SIZE);
	   for(int i = 0; i < SIZE; i++) {
		delete[] result[i];  
	   }
	   delete[] result;              
	   3.我认为一维数组更好，释放更便捷，二维数组释放时容易内存泄露,比如如果不写那个循环会止释放指针数组，导致剩下的数全部泄露。
*******************************************/

//！  根据你的设计，int result[SIZE][SIZE]{0}; result不是动态数组，无需释放