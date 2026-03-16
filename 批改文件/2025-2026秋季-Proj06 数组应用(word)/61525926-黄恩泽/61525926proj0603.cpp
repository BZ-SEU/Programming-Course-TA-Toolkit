#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
double rnd(double a, double b);
void CreateData(double arr[], double size);
double Mean(double arr[], int a, int b);
double Variance(double arr[], int a, int b);
double StdDeviation(double arr[], int a, int b);
static double math[104];

int main() {
	double arr[100];
	CreateData(arr, 100);
	for (int i = 1; i <= 100; i++) {
		cout << arr[i-1] << setw(20);
		if (i % 4 == 0)
			cout << "\n";
	}
	cout << "平均数："<<Mean(arr, 0, 99) << endl;
	cout << "方差：" << Variance(arr, 0, 99) << endl;
	cout << "标准差：" << StdDeviation(arr, 0, 99) << endl;

	return 0;
}

/**
* @brief 采用rand函数，产生[a,b]间的随机实数
* @param a 随机数区间下限
* @param b 随机数区间上限
* @return 生成的随机数
**/
double rnd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}

/**
* @brief 采用数组，求数组中arr[a]到arr[b]的平均数
* @param a 元素下限
* @param b 元素上限
* @return 求得的平均数
**/
double Mean(double arr[], int a, int b) {
	double t = 0;
	for (int i = a; i <= b; i++) {           //
		t = t + arr[i];
	}
	t = t / (b - a + 1);
	return t;
}

/**
* @brief 调用Mean函数，计算数组元素arr[a]到arr[b]的方差
* @param a 元素下限
* @param b 元素上限
* @return 求得的方差
**/
double Variance(double arr[], int a, int b) {
	double p = Mean(arr, a, b), t = 0;
	for (int i = a; i <= b; i++) {
		t = t + (arr[i] - p) * (arr[i] - p);
	}
	return t / (b - a );
}

/**
* @brief 调用Variance函数，计算数组元素arr[a]到arr[b]的标准差
* @param a 元素下限
* @param b 元素上限
* @return 求得的标准差
**/
double StdDeviation(double arr[], int a, int b) {
	double c = Variance(arr, a, b);
	c = sqrt(c);
	return c;
}

/**
* @brief 调用rand函数，产生随机数组math[]，并计算arr
* @param size 数组arr的大小
**/
void CreateData(double arr[], double size) {
	for (int i = 0; i <= size - 1; i++) {
		if (i == 0) {
			for (int j = 0; j <= 4; j++) {
				math[j] = 0.1 * rnd(-1, 1);
			}
		}
		else {
			math[i + 4] = sin(i / 50) + 0.1 * rnd(-1, 1);
		}
		if (i == 0) {
			arr[i] = Mean(math, 0, 4);
		}
		else
			arr[i] = Mean(math, i, i + 4);
	}
}