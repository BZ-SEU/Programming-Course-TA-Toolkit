#include<iostream>
#include <cstdlib>
using namespace std;
double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s);
int main()
{
	double filter[4] = { -2.5,0,1,1.5 };
	int w = 20;
	double* featuresig = new double[w];
	for(int i=0;i<w;i++)
	{
		featuresig[i] = (rand() % 20)+1;
	}
	cout << "卷积核：" << endl;
	for (int i = 0;i < 4;i++)
	{
		cout << filter[i] << "  " ;
	}
	cout << endl;
	cout << "特征信号：" << endl;
	for (int i = 0;i < w;i++)
	{
		cout << featuresig[i] << "  " ;
	}
	cout << endl;
	double* result = conv(featuresig, filter, w, 4, 2);
	int w1 = (w - 4) / 2 + 1;
	cout << "卷积后的特征值：" ;
	for (int i = 0;i <w1;i++)
	{
		cout << result[i] << "  " ;
	}
	delete[]result;
}
double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s)
{
	int w1=0;
	w1 = (fm_w - fm_f) / fm_s + 1;
	double* result = new double[w1]();
	if (w1 <= 0) {
		return nullptr;
	}
	else
	{
		for (int i = 0; i < w1; i++)
		{
			for(int j=0;j< fm_f;j++)
			{
				result[i] += fs[fm_s * i+j] * flt[j];
			}
		}
	}
	return result;
}
