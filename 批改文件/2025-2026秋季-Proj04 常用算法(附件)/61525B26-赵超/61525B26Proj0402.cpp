#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
using namespace std;

int main()
{
	double a, b, c, d, x = -10.0, xl, xr, fxl, fxr, f10, l, r, m, fl, fr, fm;
	cin >> a >> b >> c >> d;
	const double step = 1.0, epsilon = 1e-6;
	vector<double>roots;
	for (x = -10; x <= 10; x+=step)
	{
		xl = x;
		xr = x + step;
		fxl = a * pow(xl, 3) + b * pow(xl, 2) + c * xl + d;
		fxr = a * pow(xr, 3) + b * pow(xr, 2) + c * xr + d;
		f10 = a * pow(10, 3) + b * pow(10, 2) + c * 10 + d;
		if (fabs(fxl) < epsilon)
			roots.push_back(xl);
		if (fabs(f10) < epsilon)
			roots.push_back(10);
		if (fxl * fxr < 0)
		{
			l = xl;
			r = xr;
			fl = fxl;
			fr = fxr;
			while ((r - l) > epsilon)
			{
				m = 0.5 * (l + r);
				fm = a * pow(m, 3) + b * pow(m, 2) + c * m + d;
				if (fabs(fm) < epsilon)
					break;
				if (fl * fm < 0)
				{
					r = m;
					fr = fm;
				}
				else
				{
					l = m;
					fl = fm;
				}
			}
			roots.push_back(m);
		}
	}
	cout << roots[0] << setw(15) << roots[1] << setw(15) << roots[2];
}

/*
* a)通过每次x改变时判断左端点值是否等于零，并单独判断右端点值
* b)还可以用牛顿迭代法
*/