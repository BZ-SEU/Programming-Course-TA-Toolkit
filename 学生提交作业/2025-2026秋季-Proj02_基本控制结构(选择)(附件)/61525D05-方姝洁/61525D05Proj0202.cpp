//直角坐标转换极坐标

#include<iostream>
#include<cmath>
using namespace std;

int main() {
	double x, y,pai,r,theta;
	pai =acos( - 1); //π的值，英文PI
	cout << "直角坐标：" << endl;
	cin >> x >> y;
	r=sqrt(x*x+y*y);
	if (x == 0) {
		if (y > 0) {
			theta = pai / 2;
		}
		else if (y == 0) {
			theta = 0;
		}
		else {
			theta = -1 * pai / 2;
		}
	}
	else if (x > 0) {
		theta =atan2(y,x);
	}
	else {
		double alpha,beta;
		beta = fabs(y / x);
		alpha =atan(beta);
		if (y > 0) {
			theta = pai - alpha;
		}
		else if (y == 0) {
			theta = 0;
		}
		else {
			theta = -1 * pai + alpha;
		}
	}
	cout << "极坐标： (" << r << "," << theta << ")" << endl;
}