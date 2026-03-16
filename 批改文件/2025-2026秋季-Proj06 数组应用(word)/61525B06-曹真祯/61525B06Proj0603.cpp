#include<iostream>
#include<cmath>
#include<iomanip>
#include<ctime>
using namespace std;

double rnd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}

double signal_(int n) {
	double zeta = rnd(-1.0, 1.0);
	return sin(n / 50.0) + 0.1 * zeta;
}

void CreateData(double signal_filtered[]) {
	double arr[5];
	double sum = 0;
	for (int i = 0; i < 5; i++) {
		arr[i] = signal_(0);
		sum += arr[i];
	}

	signal_filtered[0] = sum / 5.0;

	for (int j = 1; j < 100; j++) {
		for (int k = 0; k < 4; k++) {
			arr[k] = arr[k + 1];
		}
		arr[4] = signal_(j);
		signal_filtered[j] = (arr[0] + arr[1] + arr[2] + arr[3] + arr[4]) / 5.0;
	}
	return;
}

double Mean(double signal[], int size) {
	double sum = 0;
	for (int i = 0; i < size; i++) {
		sum += signal[i];
	}
	return sum / size;
}

double Variance(double signal[], int size) {
	double sum = 0;
	for (int i = 0; i < size; i++) {
		sum += (signal[i] - Mean(signal, size)) * (signal[i] - Mean(signal, size));
	}
	return sum / (size - 1);
}

double StdDeviation(double signal[], int size) {
	double var = Variance(signal, size);
	return sqrt(var);
}

int main() {

	srand(time(NULL));

	double signal[100];
	double signal_filtered[100];

	for (int i = 0; i < 100; i++) {
		signal[i] = signal_(i);
	}

	CreateData(signal_filtered);

	cout << "数据统计与分析：" << endl;
	cout << endl; 
	cout << "原始信号：" << endl;
	cout << "均值" << Mean(signal, 100) << endl;
	cout << "方差" << Variance(signal, 100) << endl;
	cout << "标准差" << StdDeviation(signal, 100) << endl;

	cout << endl;
	cout << "滤波信号：" << endl;
	cout << "均值" << Mean(signal_filtered, 100) << endl;
	cout << "方差" << Variance(signal_filtered, 100) << endl;
	cout << "标准差" << StdDeviation(signal_filtered, 100) << endl;

	return 0;
}