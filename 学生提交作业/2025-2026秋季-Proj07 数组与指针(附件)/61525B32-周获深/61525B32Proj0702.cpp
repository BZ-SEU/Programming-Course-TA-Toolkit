// 中值滤波

#include <iostream>
#include <iomanip>
using namespace std;
const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int *arr, int size) {
    for(int i=0;i<size-1;++i){
        for(int j=0;j<size-1-i;++j){
            if(arr[j]>arr[j+1]){
                int temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
    }
    return arr[size/2];
}


//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/
void medianFilter(int (*image)[SIZE], int *result, int size_x, int size_y)
{
	// Your Code
    for(int i=0;i<size_x;++i){
        for(int j=0;j<size_y;++j){
            int w[9];
            int idx=0;
            int num=9;
            for(int dx=-1;dx<=1;++dx){
                for(int dy=-1;dy<=1;++dy){
                    int x=i+dx;
                    int y=j+dy;
                    if(x<0) {
                        num--;
                        continue;
                    }
                    if(x>=size_x){
                        num--;
                        continue;
                    } 
                    if(y<0) {
                        num--;
                        continue;
                    }
                    if(y>=size_y){
                        num--;
                        continue;
                    }
                    w[idx++]=image[x][y];
                }
            }
            result[i*size_y+j]=median(w,num);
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
	int *result = new int[SIZE * SIZE];
    if (!result) {
        cerr << "内存不够!" << endl;
        return 1;
    }

	// 执行中值滤波
    medianFilter(image, result, SIZE, SIZE);


	// 输出原始图像
	cout << "Image:\n";
	for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << setw(4) << image[i][j];
        }
        cout << endl;
    }

	// 输出处理结果
	cout << "\nResult:\n";
	for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << setw(4) << result[i * SIZE + j];
        }
        cout << endl;
    }

	// 其它必要处理
    delete[] result;

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
       函数原型应该如何定义？main函数中如何调用该函数？
       你认为哪种实现方案更好？简述理由。
答：函数原型可以定义为：    
void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y)
main函数中调用该函数的方式为：
medianFilter(image, result, SIZE, SIZE);
一维数组更灵活

*******************************************/