#include<iostream>
using namespace std;

int main() {
	int r, S, V, m, p = 7.8, PI = 3.1415926;
		cout << "ÊäÈëÇòµÄ°ë¾¶:";
		cin >> r;
	    S = PI * r * r;
	    V = r * r * r * PI * 4 / 3;
	    m = V * p;
		cout << "r:" << r << "S:" << S << "V:" << V << "m:" << m << endl;
		return 0;
}