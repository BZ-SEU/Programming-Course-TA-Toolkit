#include <iostream>
#include <cmath>
using namespace std;

int main()
{
	int p = 2, q = 4, r = 4, s = 4, i = 0;
	double epsilon = 1e-8;
	for (p = 2; p <= 4; p++)
	{
		for (q = 2; q <= 6; q++)	//？枚举上限可代码计算获得
		{
			for (r = 2; r <= 42; r++)	//？枚举上限可代码计算获得
			{
				for (s = 4; s <= 42; s++)	//？s可计算得到
				{
					if (fabs(1.0 / (double)p + 1.0 / (double)q + 1.0 / (double)r + 1.0 / (double)s-1) <epsilon  && q >= p && r >= q && s >= r)
					{
						cout << "solution;" << "(" << p << "," << q << "," << r << "," << s << ")" << endl;
						i++;
					}
				}
			}
		}
	}
	cout << i << " " << "integer solutions";
}

/*
* example中s最大是42，可知上界是42
*/