// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int* arr,int size){
    int mid=size/2;
    // 简单排序（冒泡）后取中值
    for (int i = 0; i < size - 1; ++i)
        for (int j = 0; j < size - i - 1; ++j)
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
    return arr[mid];

}


//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/

void medianFilter(int image[][SIZE], int result[][SIZE], int size_x, int size_y)
{
	int OperatorFull[9],OperatorConer[4],OperatorLine[6];
    for(int X=0;X<size_x;X++){
        for(int Y=0;Y<size_y;Y++){
            if(X==0&&Y==0){
                OperatorConer[0]=image[0][0];
                OperatorConer[1]=image[0][1];
                OperatorConer[2]=image[1][0];
                OperatorConer[3]=image[1][1];
                result[0][0]=median(OperatorConer,4);
            }
            else if(X==0&&Y==size_y-1){
                OperatorConer[0]=image[0][size_y-1];
                OperatorConer[1]=image[0][size_y-2];
                OperatorConer[2]=image[1][size_y-1];
                OperatorConer[3]=image[1][size_y-2];
                result[0][size_y-1]=median(OperatorConer,4);
            }
            else if(X==size_x-1&&Y==0){
                OperatorConer[0]=image[size_x-1][0];
                OperatorConer[1]=image[size_x-2][0];
                OperatorConer[2]=image[size_x-1][1];
                OperatorConer[3]=image[size_x-2][1];
                result[size_x-1][0]=median(OperatorConer,4);
            }
            else if(X==size_x-1&&Y==size_y-1){
                OperatorConer[0]=image[size_x-1][size_y-1];
                OperatorConer[1]=image[size_x-2][size_y-1];
                OperatorConer[2]=image[size_x-1][size_y-2];
                OperatorConer[3]=image[size_x-2][size_y-2];
                result[size_x-1][size_y-1]=median(OperatorConer,4);
            }
            else if(X==0){
                OperatorLine[0]=image[0][Y];
                OperatorLine[1]=image[0][Y-1];
                OperatorLine[2]=image[0][Y+1];
                OperatorLine[3]=image[1][Y];
                OperatorLine[4]=image[1][Y-1];
                OperatorLine[5]=image[1][Y+1];
                result[0][Y]=median(OperatorLine,6);
            }
            else if(X==size_x-1){
                OperatorLine[0]=image[size_x-1][Y];
                OperatorLine[1]=image[size_x-2][Y];
                OperatorLine[2]=image[size_x-1][Y-1];
                OperatorLine[3]=image[size_x-2][Y-1];
                OperatorLine[4]=image[size_x-1][Y+1];
                OperatorLine[5]=image[size_x-2][Y+1];
                result[size_x-1][Y]=median(OperatorLine,6);
            }
            else if(Y==0){
                OperatorLine[0]=image[X][0];
                OperatorLine[1]=image[X-1][0];
                OperatorLine[2]=image[X+1][0];
                OperatorLine[3]=image[X][1];
                OperatorLine[4]=image[X-1][1];
                OperatorLine[5]=image[X+1][1];
                result[X][0]=median(OperatorLine,6);
            }
            else if(Y==size_y-1){
                OperatorLine[0]=image[X][size_y-1];
                OperatorLine[1]=image[X-1][size_y-1];
                OperatorLine[2]=image[X+1][size_y-1];
                OperatorLine[3]=image[X][size_y-2];
                OperatorLine[4]=image[X-1][size_y-2];
                OperatorLine[5]=image[X+1][size_y-2];
                result[X][size_y-1]=median(OperatorLine,6);
            }
            else{
                OperatorFull[0]=image[X-1][Y-1];
                OperatorFull[1]=image[X-1][Y];
                OperatorFull[2]=image[X-1][Y+1];
                OperatorFull[3]=image[X][Y-1];
                OperatorFull[4]=image[X][Y];
                OperatorFull[5]=image[X][Y+1];
                OperatorFull[6]=image[X+1][Y-1];
                OperatorFull[7]=image[X+1][Y];
                OperatorFull[8]=image[X+1][Y+1];
                result[X][Y]=median(OperatorFull,9);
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
	int result[SIZE][SIZE];

	// 执行中值滤波
	medianFilter(image,result,SIZE,SIZE);

	// 输出原始图像
	std::cout << "Image:\n";
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            std::cout << image[i][j] << ' ';
        }
        std::cout << '\n';
    }

	

	// 输出处理结果
	std::cout << "\nResult:\n";
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            std::cout << result[i][j] << ' ';
        }
        std::cout << '\n';
    }


	// 其它必要处理
	

	return 0;
}


/******************************************
简答题：如果将函数medianFilter中的参数image、result数据类型改为二维数组形式，
       函数原型应该如何定义？main函数中如何调用该函数？
       just like what i write in the code above.
       你认为哪种实现方案更好？简述理由。
       i think 2 dim array is better because pointer is too complex to use.
       if i use pointer i can't finish my work in time.
       i need more for loop and more check.
       code is too massive!!





*******************************************/