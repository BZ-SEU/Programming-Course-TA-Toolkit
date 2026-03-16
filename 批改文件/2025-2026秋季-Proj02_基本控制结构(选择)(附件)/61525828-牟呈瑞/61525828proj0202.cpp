#include<iostream>
#include<cmath>
using namespace std;
int main()
{
	const double PI = 3.14159265358;
	double x, y,r,theta;
	cin >> x >> y;		//？ 输入应给出必要的提示信息
	r = sqrt(x * x + y * y);
	theta = (atan2(y, x) * 180 / PI >=0)?atan2(y, x) * 180 / PI : atan2(y, x) * 180 / PI + 360;		//？ 表达式可简化，避免多次相同计算
	cout << r << "\t" << theta<<"\t";
	if (x == 0 && y == 0)
		cout << "@ Origin";
	else
		if (x == 0 && y != 0)
			cout << "@ Y axis";
		else
			if (x != 0 && y == 0)
				cout << "@ X axis";
			else
				if (x > 0 && y > 0)
					cout << "@ First quadrant";
				else
					if (x < 0 && y>0)
						cout << "@ Second quadrant";
					else
						if (x < 0 && y < 0)
							cout << "@ Third quadrant";
						else
								cout << "@ Forth quadrant";
	return 0;
}