//实现信号的生成和滤波
#include<iostream>
#include<cmath>
#include<cstdlib>
#include<ctime>
#include<iomanip>
using namespace std;

void CreateData(int n, double sig[], double f[]);//实现信号的生成和滤波，产生 100 个经过滤波的数字的信号序列
double rnd(double a, double b); // -1 至 1 之间随机数误差𝜁 生成
double Mean(double x[], int N, int begin);//均值
double Variance(double x[], int N, int begin);//方差
double StdDeviation(double x[], int N, int begin); //标准差

int main() {
	srand(time(0));
	double sig[104] = { 0 }, f[100] = { 0 };
	int N = 100,i=0;

	CreateData(100, sig, f);
	//结果输出
	cout << "生成的信号序列为：" << endl;
	for (i = 0; i < 104; i++) {
		cout << setw(15) << sig[i] << '\t';
		if (!((i + 1) % 10))
			cout << '\n';
	}
	cout <<'\n' << '\n' << "生成的滤波结果为：" << endl;
	for (i = 0; i < 100; i++) {
		cout << setw(15) << f[i] << '\t';
		if (!((i + 1) % 10))
			cout << '\n';
	}
	cout << '\n' << '\n' << "计算滤波结果时所用五个数据的方差为：" << endl;
	for (i = 0; i < 100; i++) {
		cout << setw(15) << Variance(sig,5,i) << '\t';
		if (!((i + 1) % 10))
			cout << '\n';
	}
	cout << '\n' << '\n' << "计算滤波结果时所用五个数据的标准差为：" << endl;
	for (i = 0; i < 100; i++) {
		cout << setw(15) << StdDeviation(sig, 5, i) << '\t';
		if (!((i + 1) % 10))
			cout << '\n';
	}
	return 0;
}

/**
* @brief 采用CreateData函数，实现信号的生成和滤波，产生 100 个经过滤波的数字的信号序列
* @param n 经过滤波的信号序列数
* @param sig[] 未经过滤波的信号序列
* @param f[] 经过滤波的信号序列
* @return void
**/
void CreateData(int n, double sig[], double f[]) {
	for (int i = 0; i < n; i++) {
		if (!i) {
			for (int j = 0; j < 5; j++)
				sig[j] = 0.1 * rnd(-1, 1);
		}
		else
			sig[i + 4] = sin(i / 50) + 0.1 * rnd(-1, 1);
	}
	for (int k = 0; k < n; k++)
		f[k] = Mean(sig, 5, k);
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
* @brief 采用Mean函数，求数组指定区间的均值
* @param x[] 存储数据的数组
* @param N 区间长度
* @param begin 起始下标
* @return 数组指定区间的均值
**/
double Mean(double x[], int N, int begin) {
	double sum = 0;
	for (int i = begin; i < begin+N; i++) {
		sum += x[i];
	}
	return sum / N;
}
/**
* @brief 采用Variance函数，求数组指定区间的方差
* @param x[] 存储数据的数组
* @param N 区间长度
* @param begin 起始下标
* @return 数组指定区间的方差
**/
double Variance(double x[], int N, int begin) {
	double sum = 0;
	double aver = Mean(x, N, begin);
	for (int i = begin; i < begin + N; i++) {
		sum += (x[i] - aver) * (x[i] - aver);
	}
	return sum / (N - 1);

}
/**
* @brief 采用StdDeviation函数，求数组指定区间的标准差
* @param x[] 存储数据的数组
* @param N 区间长度
* @param begin 起始下标
* @return 数组指定区间的标准差
**/
double StdDeviation(double x[], int N, int begin) {
	return sqrt(Variance(x, N, begin));
}
//改进方案：
//（from deepseek）使用指针作为求均值、求方差、求标准差等的函数参数，并且省略begin参数，有利于提升代码的可读性和意图的清晰表达
