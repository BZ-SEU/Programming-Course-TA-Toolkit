#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double rnd(double a, double b) 
{ 
	return a + rand() * 1.0 / RAND_MAX * (b - a); 
}
/**
* @brief        运用数学公式，计算一个数组的平均数
* @param  arr[] 待计算的数组
* @param  size  数组中的数的个数
* @return       计算出的平均数
**/
double Mean(double arr[],int size)
{
	double sum = 0;
	for(int i=0;i<size;i++)
	{
		sum += arr[i];
	}
	return 1.0*sum / size;
}
/**
* @brief      运用数学公式，计算一个数组的方差
* @param arr  待计算的数组
* @param size 数组中数的个数
* @return     计算出的方差
**/
double Variance(double arr[],int size)
{
	double m = Mean(arr, size);
	double sum = 0;
	for(int i=0;i<size;i++)
	{
		double x = (arr[i] - m) * (arr[i] - m);
		sum += x;
	}
	return sum * 1.0 / size;
}
/**
* @brief      运用数学公式以及调用方差函数，计算一组数的标准差
* @param arr  待计算的数组
* @param size 数组中数的个数
* @return     计算出的标准差
**/
double StdDeviation(double arr[],int size)
{
	return sqrt(Variance(arr, size));
}
/**
* @brief      产生一个经过滤波的信号
* @param n    最后信号序列所对应数的整数编号
* @return     产生的经过滤波的信号
**/
double CreateData(int n)
{
	double arr[5];
	if (n == 0)
	{
		for (int i = 0;i < 5;i++)
		{
			arr[i] = 0.1 * rnd(-1, 1);
		}
		return Mean(arr, 5);
	}
	if (n > 0)
	{
		for (int i = 0;i < 5;i++)
		{
			arr[i] = 0.1 * rnd(-1, 1);
		}
		for (int i = 1;i < 5;i++) {
			arr[i - 1] = arr[i];
		}
		arr[4]=sin(1.0*n/50)+0.1 * rnd(-1, 1);
		return Mean(arr, 5);
	}
}
int main()
{
	double xinhao[100];
	for (int i = 1;i <= 100;i++)
	{
		xinhao[i-1] = CreateData(i);
		cout <<setw(6)<< xinhao[i] << "  ";
		if (i % 6 == 0)
			cout << endl;
    }
	return 0;
}