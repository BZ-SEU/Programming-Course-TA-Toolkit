#include <iostream>
#include <cmath>
#include <cstdlib> 
#include <ctime>  
using namespace std;

//随机数误差𝜁生成方式：
double rnd(double a, double b)
{
	srand(time(nullptr));
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}

//产生信号序列
void CreateData(double s[])
{
	double sum = 0,a[110] = {};
	for (int n = 0; n < 100; n++)
	{
		if (n == 0)
		{
			for (int i = 0; i < 5; i++)
			{
				a[i] = 0.1 * rnd(-1, 1);
				sum += a[i];
			}
			s[0] = sum / 5;
		}
		else
		{
			a[n + 5] = sin(n / 50.0) + 0.1 * rnd(-1, 1);
			sum = sum + a[n + 4] - a[n - 1];
			s[n] = sum / 5;
		}
	}
}

//求均值
double Mean(double s[],int N)
{
	double sum = 0;
	for (int i = 0; i < N; i++)
	{
		sum += s[i];
	}
	double mean = sum / N;
	return mean;
}


//求方差
double Variance(double s[], int N)
{
	double mean = Mean(s,N), sum1 = 0;
	for (int i = 0; i < N; i++)
	{
		
		sum1 += (s[i]-mean)* (s[i] - mean);
	}
	double Variance = 1.0 / (N - 1) * sum1;
	return Variance;
}

//求标准差
double StdDeviation(double s[], int N)
{
	double StdDeviation = sqrt(Variance(s, N));
	return StdDeviation;
}


int main()
{
	double s[100] = {};
	CreateData(s);
	cout<<"均值="<<Mean(s, 100) << endl;
	cout <<"方差="<< Variance(s, 100) << endl;
	cout <<"标准差=" <<StdDeviation(s, 100) << endl;
}