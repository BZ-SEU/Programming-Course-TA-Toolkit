#include<iostream>
#include<cmath>
using namespace std;
double rnd(double a, double b) { return a + rand() * 1.0 / RAND_MAX * (b - a); }
void OrignalData(double s[]) {
	for (int i = 0; i < 5; i++)
		s[i] = rnd(-1, 1);
	for (int i = 1; i < 100; i++) 
		s[i + 4] = sin(i * 0.02 + 0.1 * rnd(-1, 1));
}/**
 * @brief    生成未滤波初始数组。前五个以0为n，后99个分别对应n大于0情况
 * @param s  数组
 **/
void CreateData(double s[]) {
	for (int i = 0; i < 100; i++)
		s[i] = (s[i] + s[i + 1] + s[i + 2] + s[i + 3] + s[i + 4]) / 5;
}/**
 * @brief    滤波数组，重复利用数组节省空间，最后遗留四个无用数组空间
 * @param s  数组
 **/
double Mean(double s[]){
	double sum = 0;
	for (int i = 0; i < 100; i++)
		sum = sum + s[i];
	return sum / 100;
}/**
 * @brief    求平均值
 * @param s  已滤波数组
 * @return   平均值
 **/
double Variance(double s[]){
	double x_ = Mean(s), sum = 0;
	for (int i = 0; i < 100; i++)
		sum = sum + (s[i] - x_) * (s[i] - x_);
	return sum / 99;
}/**
 * @brief    求方差
 * @param s  已滤波数组
 * @return   方差
 **/
double StdDeviation(double s[]){
	return sqrt(Variance(s));
}/**
 * @brief    求标准差
 * @param s  数组
 * @return   标准差
 **/
int main() {
	double s[104];
	OrignalData(s);
	CreateData(s);
	double x_ = Mean(s);
	double s2n = Variance(s);
	double sn = StdDeviation(s);
	cout << "The mean is " << x_ << endl
		<< "The variance is " << s2n << endl
		<< "The standard deviation is " << sn << endl;
}