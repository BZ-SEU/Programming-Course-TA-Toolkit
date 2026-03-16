#include <iostream>
#include <cstdlib>
#include <cmath>
using namespace std;


//卷积函数conv
double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s)
{
	int w1 = round((fm_w - fm_f) / fm_s + 1);
	double* result = new double[w1];
	for (int i = 0; i < w1; i++)
	{
		double sum{};
		int start = i * fm_s;
		for (int j = 0; j < fm_f; j++)
		{
			sum += fs[start + j] * flt[j];
		}
		result[i] = sum;
	}
	return result;
}

int main()
{
	double filter[4] = { -2.5 , 0 , 1 , 1.5 };
	cout << "卷积核：" << endl;
	for (int i = 0; i < 4; i++)
	{
		cout << filter[i] << '\t';
	}
	const int w = 20, f = 4, s = 2;
	double featuresig[w] = {};
	srand(1);
	cout << endl << "特征信号：" << endl;
	for (int i = 0; i < w; i++)
	{
		featuresig[i] = rand() % 20 + 1;
		cout << featuresig[i] << '\t';
		if ((i + 1) % 10 == 0)
		{
			cout << endl;
		}
	}
	double* result = conv(featuresig, filter, w, f, s);
	cout << "卷积后的特征值："<<endl;
	for (int i = 0; i <= (w-f)/s; i++)
	{
		cout << result[i] << '\t';
	}
	delete[] result;
}

//分析毛刺
//int main()
//{
//	double filter_maoci[3] = { -0.5 , 1 , -0.5 };
//	double filter_shangsheng[3] = { -1,0,1 };
//	const int w = 27, f = 3, s = 2;
//	double featuresig[27] = {1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0};
//	cout << endl << "特征信号：" << endl;
//	for (int i = 0; i < w; i++)
//	{
//		cout << featuresig[i] << '\t';
//		if ((i + 1) % 10 == 0)
//		{
//			cout << endl;
//		}
//	}
//	double* result_maoci = conv(featuresig, filter_maoci, w, f, s);
//	double* result = conv(featuresig, filter_shangsheng, w, f, s);
//	delete[] result_maoci;
//	delete[] result;
//}

//（没看懂