#include<iostream>
#include<cmath>
#include<iomanip>

using namespace std;

/*
@brief 采用rand函数，产生[a,b]间的随机实数
@param a 随机数区间下限
@param b 随机数区间上限
@return 生成的随机数
*/
double rnd(double a, double b) { return a + rand() * 1.0 / RAND_MAX * (b - a); }
/*
调用数学函数sin和rand随机数，根据所给公式计算s
以-1为下界
以1为上界
*/
double s(int n) {
	return sin(n / 50.0) + 0.1 * rnd(-1, 1);
}
/*
定义信号序列产生函数
利用两个数组
先产生origin原数据
后利用原数据进行滤波产生信号序列
*/
void CreateData(double signal[]) {
	int count{ 0 };
	double origin[104] = { 0 };
	for (int i = 0; i < 5; i++) {
		origin[i] = s(0);
	}
	for (int n = 5; n < 104; n++) {
		origin[n] = s(n);
	}
	for (int i = 0; i < 100; i++) {
		signal[i] = (origin[i] + origin[i + 1] + origin[i + 2] + origin[i + 3] + origin[i + 4]) / 5.0;
	}
}
/*
定义函数计算平均值
用循环得到加和
再计算平均值
*/
double mean(double num[], double n) {
	int sum{ 0 };
	for (int i = 0; i < 100; i++) {
		sum += num[i];
	}
	return sum / n;
}
/*
定义函数计算方差
根据方差公式先进行加和后进行除法
*/
double variance(double num[], double n) {
	double vasum{ 0 };
	for (int i = 0; i < 100; i++) {
		vasum += (num[i] - mean(num, n)) * (num[i] - mean(num, n));
	}
	return vasum / (n - 1);
}
/*定义函数计算标准差*/
double StdDeviation(double num[], double n) {
	return sqrt(variance(num, n));
}

int main() {
	double signal[100] = { 0 };
	CreateData(signal);
	cout << "信号序列:" << endl;
	for (int i = 0; i < 100; i++) {
		cout<<setw(12)<<signal[i];
		if ((i+1) % 5 == 0) {
			cout << '\n';
		}
	}
	cout <<"信号平均值："<< mean(signal, 100) << endl <<"信号方差  ："<< variance(signal, 100) << endl <<"信号标准差："<< StdDeviation(signal, 100) << endl;
}