/*对于区间端点可能为根，我先判断左端点是否为根：若是，为避免重复验证端点，此时不再检查右端点，
下一个区间还会检查左端点；若不是，则检查右端点：若右端点为根，则跳过下一区间，因为两解间距离大于等于一；*/
#include<iostream>
#include<cmath>
using namespace std;
int main()
{
	double a, b, c, d,min,max,x1=0,x2=0,x3=0;
	cout << "输入系数a,b,c,d(a!=0)";
	cin >> a >> b >> c >> d;
	for(int i=-10;i<=10;i++)
	{
		//判断这一区间内有解
		if ((a * pow(i, 3) + b * pow(i, 2) + c * i + d) * (a * pow(i + 1, 3) + b * pow(i + 1, 2) + c * (i + 1) + d) <= 0) {
			max = i + 1;
			min = i;
			//判断左端点是否为解
			if ((a * pow(i,3) + b *pow(i,2) + c * i + d) == 0)
			{
				x3 = x2;
				x2 = x1;
				x1 = i;
			}
			//判断右端点是否为解 
			else if ((a * pow(i + 1, 3) + b * pow(i + 1, 2) + c * (i + 1) + d) == 0)
				{
					x3 = x2;
					x2 = x1;
					x1 = i+1;
					i++;
				}
			//左右都非解
			else 
			{
				//二分法
				while (fabs(a* pow((max+min)/2,3) + b *pow( (max + min) / 2,2)+ c * (max + min) / 2 + d) >= 10e-6)
				 {
					 if ((a * pow((max + min) / 2, 3) + b * pow((max + min) / 2, 2) + c * (max + min) / 2 + d)* (a * pow(i, 3) + b * pow(i, 2) + c * i + d) <= 0)
						 max = (max + min) / 2;
					 else min= (max + min) / 2;
				 }
				 x3 = x2;
				 x2 = x1;
				 x1 = (max+min)/2;
			 }
		}
	}
	cout << x3<<'\t' << x2 << '\t' << x1;
	return 0;
}