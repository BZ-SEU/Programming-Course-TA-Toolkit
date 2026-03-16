#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

/**
* @brief 采用rand函数，产生[a,b]间的随机实数
* @param a 随机数区间下限
* @param b 随机数区间上限
* @return 生成的随机数
**/
double rnd(double a, double b) { return a + rand() * 1.0 / RAND_MAX * (b - a); }

/**
* @brief 求一组信号值的平均数
* @param nums[] 存储这组信号值的数组
* @param size 数组的大小
* @return 平均数
**/
double Mean(double nums[], int size)
{
	double sum = 0;
	for (int index = 0; index < size; index++) sum += nums[index];
	return (sum / size);
}

/**
* @brief 求一组信号值的方差
* @param nums[] 存储这组信号值的数组
* @param size 数组的大小
* @return 方差
**/
double Variance(double nums[], int size)
{
	double sum = 0;
	double mean = Mean(nums, size);
	for (int index = 0; index < size; index++)
	{
		sum += (nums[index] - mean) * (nums[index] - mean);
	}
	return (sum / (size - 1));
}

/**
* @brief 求一组信号值的标准差
* @param nums[] 存储这组信号值的数组
* @param size 数组的大小
* @return 标准差
**/
double StdDeviation(double nums[], int size)
{
	return sqrt(Variance(nums, size));
}

/**
* @brief 实现信号的生成和滤波
* @param data[] 用于存储信号数据的数组
* @param signal[] 用于经过滤波的数字信号
* @return
**/
void CreateData(double data[], double signal[])
{
	for (int n = 0; n < 100; n++)
	{
		if (n == 0)
		{
			for (int index = 0; index <= 4; index++)
			{
				data[index] = 0.1 * rnd(-1, 1);
			}
		}
		else
		{
			data[n + 4] = sin(n / 50.0) + 0.1 * rnd(-1, 1);
		}
		signal[n] = Mean(&data[n], 5);
	}
}

int main()
{
	// 1. 验证信号生成
	cout << "------------------------------------------------信号序列生成------------------------------------------------" << endl;
	double data[104], signal[100];
	CreateData(data, signal);

	for (int i = 0; i < 100; i++)
	{
		cout << setw(12) << signal[i];
		if ((i + 1) % 10 == 0) cout << endl;
	}
	
	// 2. 验证平均数
	cout << "上述信号序列的平均数为" << Mean(signal, 100) << endl;

	// 3. 验证方差
	cout << "上述信号序列的方差为" << Variance(signal, 100) << endl;

	// 4. 验证标准差
	cout << "上述信号序列的标准差为" << StdDeviation(signal, 100) << endl;
	
	
}