#include<iostream>
#include<cmath>
#include<cstdlib>
using namespace std;
//生成随机数
double rnd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}
//求均值
double Mean(double data[], int N) {
	double sum = 0;
	for (int i = 0; i < N; i++) {
		sum += data[i];
	}
	return sum / N;
}
//求方差
double Variance(double data[], int N) {
	double mean = Mean(data, N);
	double sum = 0;
	if (N <= 1) return 0;//避免除零错误
	for (int i = 0; i < N; i++) {
		sum = sum + (data[i] - mean) * (data[i] - mean);
	}
	return sum / (N - 1);
}
//求标准差
double StdDeviation(double data[], int N) {
	double vari = Variance(data, N);
	return sqrt(vari);
}
//创造数据
void creatData(double filtered[], double raw[]) {
	// 初始化随机数种子
	srand((unsigned int)time(NULL));

	for (int i = 0; i < 5; i++) {
		double ksai = rnd(-1, -1);
		raw[i] = ksai * 0.1;
	}
	filtered[0] = Mean(raw, 5);

	for (int n = 1; n < 100; n++) {
		double new_raw = sin(n * 1.0 / 50.0) + rnd(-1, 1) * 0.1;
		for (int i = 0; i < 5; i++) {
			raw[i] = raw[i + 1];
		}
		raw[4] = new_raw;
		filtered[n] = Mean(raw, 5);
	}
}

int main() {
	double raw[5] = {};
	double filtered[100] = {};

	creatData(filtered, raw);

	double mean = Mean(filtered, 100);
	double vari = Variance(filtered, 100);
	double stddev = StdDeviation(filtered, 100);

	cout << "滤波后信号的统计结果: " << endl;
	cout << "均值: " << mean << endl;
	cout << "方差: " << vari << endl;
	cout << "标准差: " << stddev << endl;

	return 0;
}