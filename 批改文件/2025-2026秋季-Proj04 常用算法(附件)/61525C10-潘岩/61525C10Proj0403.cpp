#include<iostream>
using namespace std;
double cal(int p, int q, int r)
{
	double m;
	m = (p * q * r)*1.0 / (p * q * r - p * q - p * r - q * r);
	return m;
}
int main()
{
	for (int p = 2; p <= 4; p++) //先枚举p，p有单独的约束条件，这是肯定的
	{
		for (int q = p; q <= floor((3 * p) * 1.0 / (p - 1)); q++)//q只受p影响，再枚举q		//？ 应为ceil
		{
			if (q == 2) continue; //这里唯一会出问题的其实就是p=2 且 q=2 但q=2已经确定p=2 直接在这里判断即可
			for (int r = q; r <= floor(2 * 1.0 / (1.0 - 1.0 / p - 1.0 / q)); r++) //r受p q两者影响	//？ 应为ceil
			{
				if ((p * q * r - p * q - p * r - q * r) == 0) continue; //排除分母为0
				if (cal(p, q, r) == int(cal(p, q, r)) && cal(p, q, r) >= r) //直接计算s 判断是否为整数
				{
					cout << "solution:(" << p << " " << q << " " << r << " " << cal(p, q, r) << ")" << endl;
				}
			}
		}
	}
	return 0;
}