#include<iostream>
#include<iomanip>
#include<cmath>
#include<cstdlib>
#include<ctime>
using namespace std;

const int DATA_SIZE = 100;
const int FILTER_SIZE = 5;

double rnd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}
//功能：根据给定的序号n 生成一个原始信号值
//参数：int n 表示信号序列中的序号（从0开始）
//返回值类型：double 表示生成的信号值
double generateSignal(int n) {  
	double zeta = rnd(-1.0, 1.0);
	return sin(n / 50.0) + 0.1 * zeta;
}

void CreateData(double filterData[]) {
	double recentSignals[FILTER_SIZE] = { 0 };
	for (int n = 0; n < DATA_SIZE; n++) {
		double currentSignal = generateSignal(n);
		recentSignals[n % FILTER_SIZE] = currentSignal;
		double sum = 0;
		int count = 0;
		if (n < FILTER_SIZE) {
			for (int i = 0; i <= n; i++) {
				sum += recentSignals[i];
				count;
			}
		}
		else {
			for (int i = 0; i < FILTER_SIZE; i++) {
				sum += recentSignals[i];
				count++;
			}
		}
		filterData[n] = sum / count;
	}
}

double Mean(double data[], int size) {     //信号均值
	double sum = 0;
	for (int i = 0; i < size; i++) {
		sum += data[i];
	}
	return sum / size;
}
double Variance(double data[], int size) {   //方差
	if (size <= 1)return 0;
	double mean = Mean(data, size);
	double sum = 0;
	for (int i = 0; i < size; i++) {
		double diff = data[i] - mean;
		sum += diff * diff;
	}
	return sum / (size - 1);
}
double StdDeviation(double data[], int size) {  //标准差
	return sqrt(Variance(data, size));
}

int main() {
	srand(time(nullptr));
	double filteredData[DATA_SIZE];
	CreateData(filteredData);
	double mean = Mean(filteredData, DATA_SIZE);
	double variance = Variance(filteredData, DATA_SIZE);
	double stdDev = StdDeviation(filteredData, DATA_SIZE);

	cout << "信息分析结果：" << endl;
	cout << "均值：" << fixed << setw(6) << mean << endl;
	cout << "方差：" << variance << endl;
	cout << "标准差" << stdDev << endl;

	cout << "\n前10个滤波信号：" << endl;
	for (int i = 0; i < 10; i++) {
		cout << fixed << setprecision(4) << filteredData[i] << " ";
	}
	cout << endl;
	return 0;
}//好像有些问题跑不出来

