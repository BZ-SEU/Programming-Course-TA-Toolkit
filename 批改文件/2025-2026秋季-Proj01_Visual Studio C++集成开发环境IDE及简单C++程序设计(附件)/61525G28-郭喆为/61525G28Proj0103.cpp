#include <iostream>
#define PI 3.14    //PI为圆周率
using namespace std;
const double rou = 7.8;    //rou为密度
int main()
{
	double r, S, V, m;    //定义球的半径，表面积，体积和质量
	cout << "请输入球的半径:";
	cin >> r;
	S = 4 * PI * r * r;
	V = 4 / 3 * PI * r * r * r;			//！ 整除问题！
	m = V * rou;
	cout << "Radius r:" << r<<'\n';
	cout << "Ball surface area:" << S<<'\n';
	cout << "Ball volume:" << V<<'\n';
	cout << "Ball mass:" << m<<'\n';
	return 0;
}
