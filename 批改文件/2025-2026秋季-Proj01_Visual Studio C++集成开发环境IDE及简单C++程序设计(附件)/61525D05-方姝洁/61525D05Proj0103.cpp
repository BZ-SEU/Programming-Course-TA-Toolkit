//球的计算
#include<iostream>
using namespace std;
int main() {
	double r, s, v, m;
	cout << "输入球的半径r:";
	cin >> r;
	s = 4 * 3.14 * r * r;
	v = 4 * 3.14 * r * r * r / 3;
	m = 7.8 * v;
	cout << "Radius r:" << r << "\nBall surface area:" << 
		s << "\nBall volumn:" << v << "\nBall mass:" << m << endl;
	return 0;
	}			//！  缩进格式待优化