//求球体表面积、体积和重量
#include <iostream>
using namespace std;
const float PI = 3.1415926;			//！ 3.2415926f， 或const double PI = 3.1415926;
int main()
{
	float r = 0, S = 0, V = 0, M = 0;
	cout << "输入球体半径 r: ";
	cin >> r;
	S = 4 * PI * r * r;                    // 
	V = (4.0 / 3.0) * PI * r * r * r;      // 
	M = 7.8 * V;                           // 
	cout << "Ball radius: " << r << endl;
	cout << "Ball surface area: " << S << endl;
	cout << "Ball volume: " << V << endl;
	cout << "Ball mass: " << M << endl;
	return 0;
}