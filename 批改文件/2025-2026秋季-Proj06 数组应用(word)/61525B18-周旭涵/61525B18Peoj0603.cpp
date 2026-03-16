#include<iostream>
#include<cmath>
#include<cstdlib>
#include<ctime>

using namespace std;
/**
 * @brief 采用rand函数，产生[a,b]间的随机实数
 * @param a 随机数区间下限
 * @param b 随机数区间上限
* @return 生成的随机数
**/
double rnd(double a, double b) 
{ 
	return a + rand() * 1.0 / RAND_MAX * (b - a); 
}
/*
* @brief    采用CreateData函数，产生100个经滤波后的函数，并将其储存到data中
* @param    data数组
* @param    data数组长度
* @return   赋值后的data数组
*/
void CreateData(double* data, int size)
{
	double pre_data[104];
	for (int n = 0; n < size; n++)
	{
		if (n == 0)
		{
			for (int j = 0; j < 5; j++)
			{
				pre_data[j] = rnd(-1, 1)*0.1;
			}
		}
		else
		{
			pre_data[n + 4] = sin(n *1.0/ 50) + 0.1 * rnd(-1, 1);
		}
	}
	for (int i = 0; i < size; i++)
	{
		data[i] = (pre_data[i] + pre_data[i + 1] + pre_data[i + 2] + pre_data[i + 3] + pre_data[i + 4]) / 5;
	}
}
/*
* @brief    采用Mean函数，产生由CreateData产生数据组的均值
* @param    data数组
* @param    data数组长度
* @return   该组数据的均值
*/
double Mean(double data[],int size)
{
	double sum1 = 0;
	for (int i = 0; i < size; i++)
	{
		sum1 += data[i];
	}
	double average1 = sum1 / size;
	return average1;
}
/*
* @brief    采用Variance函数，产生由CreateData产生数据组的方差
* @param    data数组
* @param    data数组长度
* @return   该组数据的方差
*/
double Variance(double data[],double size)
{
	double sum1 = 0;
	double average = Mean(data, size);
	for (int i = 0; i < size; i++)
	{
		sum1 += (data[i]-average)* (data[i] - average);
	}
	return sum1 / (size - 1);
}
/*
* @brief    采用self_StdDeviation函数，产生由CreateData产生数据组的标准差
* @param    data数组
* @param    data数组长度
* @return   该组数据的标准差
*/
double self_StdDeviation(double data[], double size)
{
	return sqrt(Variance(data, size));
}

int main() 
{
	srand(static_cast<unsigned>(time(nullptr)));
	double data[100];
	CreateData(data,100);
	cout << "该组信号的均值为" << '\t'<<Mean(data,100)<<endl;
	cout << "该组信号的方差为" << '\t' << Variance(data, 100) << endl;
	cout << "该组信号的均值为" << '\t' << self_StdDeviation(data, 100) << endl;
}