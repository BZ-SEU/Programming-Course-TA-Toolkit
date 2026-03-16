#include<iostream>;		//？ 无需；
#include<cmath>;
int main() {
	using namespace std;
	double X, Y, R, th;
	cout << "输入直角坐标(x,y)的x,y" << endl;
	cin >> X >> Y;
	R = sqrt((X * X) + (Y * Y));
	th = atan(Y / X);
	if (X >= 0)
		th = th;
	else
		th = (th + 3.1415926535);
    cout <<"(极坐标) " << "(" << R << "," << th << ") ";		//? 极角应转换为角度[0,360）
	if (X == 0 && Y != 0)
		cout << "@ X axis";
	else if (X != 0 && Y == 0)
		cout << "@ Y axis";
	else if (X == 0 && Y == 0)
		cout << "@ Origin";
	else if (X > 0 && Y > 0)
		cout << "@ First quadrant";
	else if (X < 0 && Y > 0)
		cout << "@ Second quadrant";
	else if (X < 0 && Y < 0)
		cout << "@ Third quadrant";
	else if (X > 0 && Y < 0)
		cout << "@ Fourth quadrant";
	return 0;
}
