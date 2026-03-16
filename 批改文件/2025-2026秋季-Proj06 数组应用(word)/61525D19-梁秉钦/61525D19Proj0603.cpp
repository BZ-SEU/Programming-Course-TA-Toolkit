#include<iostream>
#include<cmath>
#include<cstdlib>
#include<ctime>
//特定区间随机数
double rnd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}
//平均数
double Mean(int start, int step, double arr[]) {//参数：起始位置，步长，求平均数的数组
	double sum = 0.0;
	//求和，取平均
	for (int i = start; i < start + step; i++) {
		sum += arr[i];
	}
	//返回平均数
	return sum / step;
}
//方差
double Variance(int start, int step, double arr[], double x_) {//参数：起始位置，步长，求方差的数组，这组数据的平均值
	double sum = 0.0;
	//求和算方差
	for (int i = start; i < start + step; i++) {
		sum += (arr[i] - x_) * (arr[i] - x_);
	}
	//返回方差
	return sum / (step - 1);
}

int main() {
	double s[120];//原始样本
	double arr1[120];//平均数样本
	double arr2[120];//方差
	double arr3[120];//标准差
	//生成样本数据
	for (int i = 0; i < 110; i++) {
		s[i] = rnd(-1.0, 1.0) + sin(double(i) / 50.0);
	//平均数数据
	for (int i = 0; i < 100; i++) {
		arr1[i] = Mean(i, 5, s);
	}
	//方差
	for (int i = 0; i < 100; i++) {
		arr2[i] = Variance(i, 5, s, arr1[i]);
	}
	//标准差
	for (int i = 0; i < 100; i++) {
		arr3[i] = sqrt(arr2[i]);
	}
	//分别打印：求平均样本、方差、标准差
	for (int i = 0; i < 100; i++) {
		std::cout << arr1[i] << "  " << arr2[i] << "  " << arr3[i] << std::endl;
	}
	return 0;
}
	}//少了一个}，程序无法编译通过