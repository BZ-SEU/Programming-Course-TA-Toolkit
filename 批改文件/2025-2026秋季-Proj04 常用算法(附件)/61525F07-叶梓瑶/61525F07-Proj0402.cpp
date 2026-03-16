//二分法求解一元三次方程根
#include<iostream>
#include<cmath>
using namespace std;
int main()
{
	double a[4] = {};        //变量说明：系数数组，全部初始化为0
	double res[3] = {}, x;     //变量说明：res[3]为根数组，x用于遍历区间
	int i, rootcounter = 0;     //i为循环控制变量，rootcounter为根的计数器
	//输入系数
	cout << "请输入一元三次方程的系数（由高到低）：";
	for (i = 0; i <= 3; i++)
		cin >> a[i];
	double tmp;
	double f_l, f_r;//变量说明：用于存储左右端点对应的的函数值
	double left, right, former_left;//变量说明：分别为左右端点

	for (x = -10; x <= 10 && rootcounter < 3; x++)
	{
		tmp = x;
		f_l = a[0] * pow(tmp, 3.0) + a[1] * pow(tmp, 2.0) + a[2] * tmp + a[3];
		++tmp;
		f_r = a[0] * pow(tmp, 3.0) + a[1] * pow(tmp, 2.0) + a[2] * tmp + a[3];
		left = x;
		right = x + 1;

		// 首先检查左端点是否为根
		if (fabs(f_l) < 1e-6)
		{
			res[rootcounter++] = left;
			continue;
		}

		// 检查右端点是否为根
		if (fabs(f_r) < 1e-6 && x < 10)
		{
			// 右端点是根，但为了避免重复，在下一个循环中处理
			continue;
		}

		if (f_l * f_r <= 0)
		{
			while (right - left > 1e-7)
			{
				double mid = (left + right) / 2;
				double f_mid = a[0] * pow(mid, 3.0) + a[1] * pow(mid, 2.0) + a[2] * mid + a[3];

				if (fabs(f_mid) < 1e-6) {
					left = mid;
					break;
				}

				if (f_l * f_mid <= 0) {
					right = mid;
					f_r = f_mid;
				}
				else {
					left = mid;
					f_l = f_mid;
				}
			}
			res[rootcounter++] = left;
		}
	}

	// 单独检查x=10的情况
	if (rootcounter < 3) {
		tmp = 10;
		f_l = a[0] * pow(tmp, 3.0) + a[1] * pow(tmp, 2.0) + a[2] * tmp + a[3];
		if (fabs(f_l) < 1e-6) {
			res[rootcounter++] = 10;
		}
	}

	cout << "该方程的三个实根为：";
	for (i = 0; i <= 2; i++)
		cout << res[i] << ' ';
	return 0;
}
/*
1）正确性：L28-L35 处理了根在左右端点的情况
2）效率：利用根的计数器，找到3个根就停止遍历，但是当x=10为根时依然需要从-10到10遍历
*/