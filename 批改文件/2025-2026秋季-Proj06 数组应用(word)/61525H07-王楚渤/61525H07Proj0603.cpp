#include<iostream>
#include<iomanip>
#include<cmath>
#include<ctime>
#include<cstdlib>
using namespace std;
double rnd(double a, double b);
void CreateData(double arr[]) {//功能：生成100个经滤波后的信号，将其存入数组
	arr[0] = 0.1 * rnd(1, -1);//参数：储存数据的数组地址
	double total = 0;//返回值：无
	for (int n = 1;n <= 495;n++) {
		total += sin(n / 50) + 0.1 * rnd(1, -1);
		if (n % 5 == 0) {
			arr[n / 5] = total / 5;
			total = 0;
		}
	}
}
double Mean(double arr[]) {//功能：求平均数
	double total=0;//参数：储存滤波信号的数组
	for (int i = 0; i < 100; i++) {//返回：平均数
		total += arr[i];
	}
	double average = total / 100;
	return average;
}
double Variance(double arr[], double average) {//功能：求方差
	double square = 0;//参数：储存滤波信号的数组，平均值
	for (int i = 0; i < 100; i++) {//返回：方差
		square += (arr[i] - average) * (arr[i] - average);
	}
	return square / 99;
}
double StdDeviation(double arr[], double average) {//功能：求标准差
	double square = 0;//参数：储存滤波信号的数组，平均值
	for (int i = 0; i < 100; i++) {//返回：标准差
		square += (arr[i] - average) * (arr[i] - average);
	}
	return pow(square / 99, 0.5);
}
int main() {
	srand(time(0));
	double arr[100] = { 0 };
	CreateData(arr);
	cout << "滤波后的信号是:" << endl;
	for (int i = 0;i <= 99;i++) {
		cout << setw(15) << arr[i] ;
		if ((i+1) % 5 == 0) cout << endl;
	}
	double average = Mean(arr);
	cout << "平均值是： " << average << endl;
	cout << "方差是： " << Variance(arr, average) << endl;
	cout << "标准差是： " << StdDeviation(arr, average) << endl;
}
double rnd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}