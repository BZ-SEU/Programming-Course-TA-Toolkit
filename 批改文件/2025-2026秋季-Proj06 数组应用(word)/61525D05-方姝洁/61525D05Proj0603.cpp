#include<iostream>
#include<iomanip>
#include<cmath>
using namespace std;

double rnd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}//生成a到b之间随机数

double s(int n) {
	return sin(n / 50.0) + 0.1 * rnd(-1, 1);
}//生成信号序列

double Mean(double original[], int size) {
	double sum = 0;
	for (int i = 0; i < size; i++)
		sum += original[i];
	return sum / size;
}//求平均值

double Variance(double original[], int size) {
	double Sn2 = 0;
	double sum2 = 0;
	for (int i = 0; i < size; i++)
		sum2 += (original[i] - Mean(original, size)) * (original[i] - Mean(original, size));
	return sum2 / (size - 1);
}//求方差

double StdDeviation(double original[], int size) {
	return sqrt(Variance(original, size));
}//求标准差

void CreateData(double filtered[], int N) {
	double latest[5];
	for (int i = 0; i < 5; i++) {
		latest[i] = s(0);
	}
	filtered[0] = Mean(latest, 5);
	for (int n = 1; n < N; n++) {
		for (int i = 0; i < 4; i++) {
			latest[i] = latest[i + 1];
		}
		latest[4] = s(n);
		filtered[n] = Mean(latest, 5);
	}
}//求滤波完成后信号
// 还要说明输入输出分别是什么，即参数和返回值

int main() {
	double filtered[100];
	CreateData(filtered, 100);
	double mean = Mean(filtered, 96);
	double variance = Variance(filtered, 96);
	double deviation = StdDeviation(filtered, 96);
	cout << "平均数：  " << mean << endl;
	cout << "方差：  " << variance << endl;
	cout << "标准差：  " << deviation << endl;
}