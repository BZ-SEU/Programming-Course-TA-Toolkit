#include<iostream>
#include<cmath>
using namespace std;
int main() {
	double a, b, c, d;
	cout << "请输入“ax^3+bx^2+cx+d”中的a，b，c，d："<<endl;
	cin >> a >> b >> c >> d;
	cout << endl;
	double i;
	int count = 0;
	for( i=(-10);i<=10;i++)
	{
		double x = i ;
		if ((a * pow(i, 3) + b * pow(i, 2) + c * i + d) * (a * pow(i + 1, 3) + b * pow(i + 1, 2) + c * (i + 1) + d) < 0)	
		{
			double step=0.5;
			while (step>1e-7)
			{
				if ((a * pow(x, 3) + b * pow(x, 2) + c * (x)+d) * (a * pow(x + step, 3) + b * pow(x + step, 2) + c * (x + step) + d) > 0)
				{
					x+=step;
				}
				else
					step=step/2.0;
				//进行二分法
			}
			cout <<x<<" ";		 
		}
		else if ((a * pow(i, 3) + b * pow(i, 2) + c * i + d) == 0)		//? 计算实数 ==0判断可能产生误差
			cout << i << " ";
	}
	return 0;
}
  