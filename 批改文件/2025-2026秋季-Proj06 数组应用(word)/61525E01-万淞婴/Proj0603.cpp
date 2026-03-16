#include<iostream>
#include<cmath>
#include<ctime>
#include<cstdlib>
#include<iomanip>
using namespace std;
void Creatdata(double arr1[],double arr2[]) {
	double sum;
	for (int n = 0; n < 100; n++) {
		if (n == 0) {
			for (int i = 0; i < 5; i++) {
				arr1[i] =  0.1 * (-1 + (rand() * 1.0) / RAND_MAX * 2);
			}
		}
		else {
			arr1[n + 4] = sin(n / 50) + 0.1 * (-1 +( rand() * 1.0) / RAND_MAX * 2);
		}
	}
	for (int j = 0; j < 100; j++) {
		sum = 0;
		for (int k = j; k <= j + 4; k++) {
			sum = sum + arr1[k];
		}
		arr2[j] = sum / 5;
	}
}//生产100个信号 
double Mean(double arr2[]) {//均值
	double sum=0;
	for (int i = 0; i < 100; i++) {
		sum = sum + arr2[i];
	}
	return sum / 100;
}
double Variance(double arr2[]) {//方差 
	double sum = 0;
	for (int i = 0; i < 100; i++) {
		sum += (arr2[i] - Mean(arr2)) * (arr2[i] - Mean(arr2));
	}
	return sum / 99;
}
double StdDeviation(double arr2[]){//标准差 
	return sqrt(Variance(arr2));
}
int main() {
	srand((unsigned int)time(0));
	double arr1[104] = { 0 }, arr2[100] = { 0 };
	Creatdata(arr1, arr2);
	cout << "100个信号为" << endl;
	for (int i = 0; i < 100; i++) {
		cout << setw(20) << arr2[i];
	}
	cout <<endl<< "平均数为" << Mean(arr2) << endl
		<< "方差为" << Variance(arr2) << endl
		<< "标准差为" << StdDeviation(arr2) << endl;
}//方差公式为什么不是/N？ 
// 计算方差时除以 (N-1)得到的是样本方差（无偏估计）。如果你想计算总体方差，应该除以N。大二概率论会学到。
