#include<iostream>
using namespace std;

int main() {
	int r, S, V, m, p = 7.8, PI = 3.1415926; // 这些数可能是小数，但你定义它们为整数，这是不好的，可能造成精度损失
		cout << "������İ뾶:";
		cin >> r;
	    S = PI * r * r;
	    V = r * r * r * PI * 4 / 3;
	    m = V * p;
		cout << "r:" << r << "S:" << S << "V:" << V << "m:" << m << endl; // 多加一些换行符使输出更美观
		return 0;
}