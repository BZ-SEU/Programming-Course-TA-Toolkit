#include<iostream>
#include<random>
#include<ctime>
using namespace std;


double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s)
{
	double* newcode = new double[(fm_w - fm_f) / fm_s + 1] {};
	int k = 0;
	for (int j = 0; j < (fm_w - fm_f) / fm_s + 1; j++)
	{
		for (int i = 0; i < fm_f; i++)
		{
			newcode[j] += flt[i] * fs[k+i];
		}
		k = k + fm_s;
	}
	return newcode;
}

void printcode(double arr[], int len)
{
	for (int i = 0; i < len; i++)
	{
		cout << arr[i] << '\t';
	}
	cout << '\n';
}

void text2(double arr[])//判断上升，毛刺
{
	double flt[2] = { 1,-1 };
	double* differ = conv(arr, flt, 26, 2, 1);
	for (int i = 0; i < 25; i++)
	{
		if (differ[i] < 0 && differ[i+1]<0)
		{
			cout << "在" << i << "位置,检测到【上升】信号" << endl;
		}
		if (differ[i]> 0 && differ[i + 1] < 0)
		{
			cout << "在" << i << "位置,检测到【毛刺】信号" << endl;
		}
	}
	delete[]differ;
}


int main()
{
	double filter[4] = { -2.5,0,1,1.5 };
	double feasing[20];
	srand(static_cast<unsigned int>(std::time(nullptr)));
	for (int i = 0; i < 20; i++)
	{
		feasing[i] = rand() % 20 + 1;
	}
	cout << "卷积核:" << endl;
	printcode(filter, 4);
	cout << "特征信号：" << endl;
	printcode(feasing, 20);
	cout << "卷积后的特征信号：" << endl;
	printcode(conv(feasing, filter, 20, 4, 2), (20 - 4) / 2 + 1);
	double arr[] = { 1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0 };
	text2(arr);
	delete[]conv(feasing, filter, 20, 4, 2);
	system("pause");
	return 0;
}



