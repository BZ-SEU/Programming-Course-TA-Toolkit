#include<iostream>
#include<cmath>
#include<random>
#include<iomanip>
#include<cstdlib>
#include<ctime>
using namespace std;
const int data_count = 100;
const int filter_window = 5;
double rnd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}
double mean(double arr[], int n) {
	double sum = 0.0;
	for (int i = 0; i <n ; i++) {
		sum += arr[i];
	}
	return sum / n;
	//功能：遍历每一个数组元素，计算总和来除以数组长度，计算平均数
	//参数：数组arr及其长度n
	//返回值：数组的平均数
}
double variance(double arr[], int n) {
	double sum = 0;
	double mean_ = mean(arr, n);
	for (int i = 0; i < n; i++) {
		sum += (arr[i] - mean_) * (arr[i] - mean_);
	}
	return sum / (n - 1);
	//功能：计算方差
	//参数：数组arr及其长度n
	//返回值：数组元素的方差
}
double stddeviation(double arr[], int n) {
	return sqrt(variance(arr, n));
	//功能：计算标准差
	//参数：数组arr及其长度n
	//返回值：标准差
}
void Createdata(double filter[], double raw[]){
	double temp5[filter_window] = { 0 };
	for (int i = 0; i < 5; i++) {
		double zeta = rnd(-1, 1);
		double s = sin(0.0 / 50) + 0.1 * zeta;
		raw[i] = s;
		temp5[i] = s;
	}
	filter[0] = mean(temp5, filter_window);
	for (int n = 1; n < data_count; n++) {
		double zeta = rnd(-1, 1);
		double s = sin(static_cast<double>(n) / 50) + 0.1 * zeta;
		raw[n + filter_window - 1] = s;
		double recent5[filter_window] = { 0 };
		int start = n;
		for (int i = 0; i < filter_window; i++) {
			recent5[i] = raw[start + i];
		}
		filter[n] = mean(recent5, filter_window);
	}
	//功能：创造出滤波数据
	//参数:数组filter和数组raw
	//返回值：生成的滤波数据
}
int main() {
	double filter[data_count] = { 0 };
	double raw[data_count + filter_window - 1] = { 0 };
	Createdata(filter, raw);
	cout << fixed << setprecision(4);
	for (int n = 0; n < data_count; n++) {
		cout << "序号n=" << n << ",滤波结果为" << filter[n] << endl;
	}
	cout << "平均数为" << mean(filter, data_count) << endl;
	cout<<"方差为"<< variance(filter, data_count) << endl;
	cout<<"标准差为"<< stddeviation(filter, data_count) << endl;
	return 0;
}


