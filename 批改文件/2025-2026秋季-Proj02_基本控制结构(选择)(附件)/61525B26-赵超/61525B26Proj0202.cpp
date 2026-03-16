//直角坐标转换为极坐标
#include <iostream>
#include <cmath>
using namespace std;

int main()
{
	double x, y;
	cout << "输入直角坐标:";
	cin >> x >> y;
	double r = sqrt(x * x + y * y);
	double theta = atan2(y, x) * 180.0 / acos(-1);
	if (theta < 0)
		theta = 360 + theta;
	else
		theta = theta;		//？ 可省
	cout << "直角坐标（" << x << "," << y << ")--->极坐标（" << r << "," << theta << ")";
	if (r == 0)
		cout << "@ Origin" << endl;
	else {
		if (theta == 0 || theta == 180)
			cout << "@ x axis" << endl;
		else if (theta == 90 || theta == 270)
			cout << "@ y axis" << endl;
		else if (0 < theta && theta < 90)
			cout << "@ First quadrant" << endl;
		else if (90 < theta && theta < 180)
			cout << "@ Second quadrant" << endl;
		else if (180 < theta && theta < 270)
			cout << "@ Third quadrant" << endl;
		else
			cout << "@ fourth quadrant" << endl;
	}
}