// 中值滤波

#include <iostream>
#include <iomanip>
using namespace std;
const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
int median(int size, int arr[]) {
	for (int i = 0; i < size-1; i++) {
		int min = arr[i];
		for (int j = i; j < size; j++) {		//？ 选择排序？算法可优化，减少“移动”
			if (arr[j] < min) {
				int a = min;
				min = arr[j];
				arr[j] = a;
			}
		}
		arr[i] = min;
	}
	int med = arr[size / 2];
	return med;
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
	for (int i = 0; i < size_x; i++) {
		for (int j = 0; j < size_y; j++) {
			int k = j * size_x + i;
			if (i > 0 && j > 0&&i<size_x-1&&j<size_y-1) {
				int arr[9] = { image[k],image[k - 1],image[k + 1],image[k - size_x],image[k - size_x + 1],image[k - size_x - 1],image[k + size_x - 1],image[k + size_x],image[k + size_x + 1] };
				result[k]=median(9, arr);
			}
			else if (i == 0 && j == 0) {
				int arr[4] = { image[k],image[k + 1],image[k + size_x],image[k + size_x + 1] };
				result[k] = median(4, arr);
			}
			else if (i == 0 && j == size_y - 1) {
				int arr[4] = { image[k],image[k - 1],image[k + size_x],image[k + size_x - 1] };
				result[k] = median(4, arr);
			}
			else if (i == size_x - 1 && j == 0) {
				int arr[4] = { image[k],image[k + 1],image[k - size_x],image[k - size_x + 1] };
				result[k] = median(4, arr);
			}
			else if (i == size_x-1 && j == size_y-1) {
				int arr[4] = { image[k],image[k - 1],image[k - size_x],image[k - size_x - 1] };
				result[k] = median(4, arr);
			}
			else if (i == 0){
				int arr[6] = { image[k],image[k + 1],image[k-1],image[k + size_x],image[k + size_x + 1],image[k+size_x-1]};
				result[k] = median(6, arr);
			}
			else if (j == 0) {
				int arr[6] = { image[k],image[k + 1],image[k - size_x],image[k + size_x],image[k + size_x + 1],image[k - size_x + 1] };
				result[k] = median(6, arr);
			}
			else if (i == size_x - 1) {
				int arr[6] = { image[k],image[k + 1],image[k - 1],image[k - size_x],image[k - size_x + 1],image[k - size_x - 1] };
				result[k] = median(6, arr);
			}
			else {
				int arr[6] = { image[k],image[k - 1],image[k - size_x],image[k + size_x],image[k + size_x - 1],image[k - size_x - 1] };
				result[k] = median(6, arr);
			}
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
	int* ima = new int[SIZE * SIZE];		//？ 无需定义，直接对二维数组image的图像处理
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			ima[i + j * SIZE] = image[i][j];
		}
	}
	int* result = new int[SIZE * SIZE];

	// 执行中值滤波
	medianFilter(ima, result, SIZE, SIZE);

	// 输出原始图像
	std::cout << "Image:\n";
	for (int i = 0; i < SIZE * SIZE; i++) {
		if ((i+1) % SIZE == 0) {
			std::cout<<setw(4) << ima[i] << std::endl;
		}
		else {
			std::cout<<setw(4) << ima[i];
		}
	}

	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE * SIZE; i++) {
		if ((i+1) % SIZE == 0) {
			std::cout <<setw(4) << result[i] << std::endl;
		}
		else {
			std::cout<<setw(4) << result[i];
		}
	}

	// 其它必要处理
	delete[]result;
	delete[]ima;
	return 0;
}

/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
	   函数原型应该如何定义？main函数中如何调用该函数？
	   你认为哪种实现方案更好？简述理由。
void medianFilter(int (*image)[SIZE], int (*result)[SIZE], int size_x, int size_y);
定义int result[SIZE][SIZE]和int image[SIZE][SIZE]
medianFilter(image,result,SIZE,SIZE)
一维数组更好，一维数组更灵活，可处理任意尺寸的图像。
*******************************************/