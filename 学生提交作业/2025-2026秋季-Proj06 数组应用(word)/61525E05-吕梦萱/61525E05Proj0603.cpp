//用公式产生信号序列，对信号模拟并分析
#include<iostream>
#include<cmath>
using namespace std;
#include<iomanip>

/**
 * @brief 采用rand函数，产生[a,b]间的随机实数
 * @param a 随机数区间下限
 * @param b 随机数区间上限
 * @return 生成的随机数
**/
double rnd(double a, double b) { return a + rand() * 1.0 / RAND_MAX * (b - a); }

/**
 * @brief 生成信号序列
 * @param n 生成的信号数量
 * @return 生成的信号序列
**/
double s(int n) {
	double s_n = sin(n / 50) + 0.1 * rnd(-1, 1);
	return s_n;
}

/**
 * @brief 进行滤波
 * @param data[] 滤波后的信号序列
**/
void createdata(double data[]) {
	double sn[104];
	//生成n=0时的信号
	for (int i = 0; i <= 4; i++) {
		sn[i] = s(0);
	}
	data[0] = (sn[0] + sn[1] + sn[2] + sn[3] + sn[4]) / 5;

	for (int i = 5; i <= 103; i++) {
		sn[i] = s(i - 4);
		data[i - 4] = (sn[i - 4] + sn[i - 3] + sn[i - 2] + sn[i - 1] + sn[i]) / 5;
	}
}

/**
 * @brief 求平均值
 * @param data[] 滤波后信号序列
 * @return 平均值
**/
double mean(double data[]) {
	double sum = 0;
	for (int i = 0; i <= 99; i++) {
		sum = sum + data[i];
	}
	double average = sum / 100.0;
	return average;
}

/**
 * @brief 求方差
 * @param data[] 滤波后信号序列
 * @return 方差
**/
double varience(double data[]) {
	double sum = 0;
	for (int i = 0; i <= 99; i++) {
		sum = sum + (data[i] - mean(data)) * (data[i] - mean(data));
	}
	double sn2 = sum / 99;
	return sn2;
}

/**
 * @brief 求标准差
 * @param data[] 滤波后信号序列
 * @return 标准差
**/
double stddeviation(double data[]) {
	double sn = sqrt(varience(data));
	return sn;
}

//进行测试
int main() {
	double data[100];
	createdata(data);
	cout << "信号序列：" << endl;
	for (int i = 0; i <= 99; i++) {
		if (i % 5 == 4) {
			cout << data[i] << endl;
		}
		else {
			cout << data[i]<<setw(20);
		}
	}
	cout << "均值为：" << mean(data) << endl;
	cout << "方差为：" << varience(data) << endl;
	cout << "标准差为：" << stddeviation(data) << endl;
}