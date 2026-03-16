#include<iostream>
#include<cmath>
using namespace std;
int main()
{
	double theta, r, x, y;
	cout << "请输入一个直角坐标" << endl;
	cin >> x >> y;
	r = sqrt(x * x + y * y);
	if (x != 0)
	{
		theta = atan(y / x);			//?  还要转换为角度:[0，360）
		cout << "极坐标为:" << (r, theta);	//？ x为0呢？
		if (x > 0)
		{
			if (y > 0)
			{
				cout << "该点在第一象限" << endl;
			}
			else if (y == 0)
			{
				cout << "该点在X轴上" << endl;
			}
			else
			{
				cout << "该点在第四象限" << endl;
			}
		if (x < 0)
		{
			if (y > 0)
			{
				cout << "该点在第二象限" << endl;
			}
			else if (y == 0)
            {
				cout << "该点在x轴上" << endl;
			}
			else
			{
				cout << "该点在第三象限" << endl;
			}
		}
	}
		else    //?  缩进格式错误
		{
		    if (y != 0)
			{
				cout << "该点在Y轴上" << endl;
			}
			else
			{
				cout << "该点为原点" << endl;
			}
		}

	}
	return 0;
}