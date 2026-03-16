#include<iostream>
#include<cmath>
using namespace std;
int main()
{
	int p, q, r;
	double s;
	int count = 0;
	for (p = 2;p <= 4;p++) 
	{
		for(q=p;q<=int((3.0/(1-1.0/p)));q++)	//？ 未考虑误差
		{
			for (r = q;r <= int((2.0 / (1 - 1.0 / p - 1.0 / q)));r++) //？ 未考虑误差
			{
				s = 1.0 / (1 - (1.0 / p) - (1.0 / q) - (1.0 / r));	//？ s处理有问题，应采用分数计算
				if (s >= r && fabs(s - round(s)) <1e-9)
				{
					if (s < 1000) {//防止分母为零的情况而出现无穷大
						cout << "solution:" << "(" << p << "," << q << "," << r << "," << s << ")" << endl;
						count++;
					}
				}
				else
					continue;
			}
		}
	}
	cout << count << " integer solutions" << endl;
	return 0;
}
//通过有限的p，q，r来确定s可能的值，再通过判断s是否为满足条件的整数来确定解，并且通过比较s与其四舍五入的整数间的差值来解决精度问题