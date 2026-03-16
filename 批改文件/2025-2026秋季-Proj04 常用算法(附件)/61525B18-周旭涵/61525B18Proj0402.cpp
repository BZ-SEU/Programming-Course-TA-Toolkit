#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double count(double x,double a,double b,double c,double d)		//？ 函数名定义为f，更好
{
	double t= a * pow(x, 3) + b * pow(x, 2) + c * x + d;
	return t;
}

int main()
{
	double a, b, c, d;
	double solve[3];
	cout << "请按序输入a,b,c,d" << endl;
	cin >> a >> b >> c >> d;
	int arr[3];
	int e = 0;
	int f = 0;
	for (int i = -10; i <=10; i++)
	{
		if (count(i,a,b,c,d)*count(i+1,a,b,c,d) < 0)
		{
			arr[f++] = i;
		}
		else if (count(i, a, b, c, d )==0)
		{
			solve[e++] = i;
		}
	}
		double x, y;
		double z = 0;
		for (int j = 0; j <3-e; j++)
		{
			x = arr[j];
			y = arr[j] + 1;
			z = (x + y) / 2;
			while (fabs(count(z, a, b, c, d)) > 1e-6)
			{
				z = (x + y) / 2;
				if (count(x, a, b, c, d)*count(z,a,b,c,d)<0)
				{
					y = z;
				}
				else if (count(y, a, b, c, d) * count(z, a, b, c, d) < 0)
				{
					x = z;
				}
			}
			solve[e++] = z;
		}
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2-i; j++)
			{
				if (solve[j] > solve[j + 1])
				{
					double temp = solve[j];
					solve[j] = solve[j + 1];
					solve[j + 1] = temp;
				}
			}
		}
		for (int j = 0; j < 3; j++)
		{
			cout << solve[j] <<setw(4);
		}
	
	system("pause");
	return 0;

}

//端点可能为零，也可能不为零，所以要分类讨论，总根数为3，故若整数根个数为i，则二分法需讨论3-i个根。
//先考虑整数根情况，可减少二分法次数，提高效率