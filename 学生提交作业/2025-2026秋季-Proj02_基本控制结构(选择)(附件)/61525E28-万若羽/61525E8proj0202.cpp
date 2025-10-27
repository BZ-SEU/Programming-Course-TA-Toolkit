#include<iostream>
#include<cmath>
using namespace std;
int main() {
	const double pi = acos(-1);
	double x, y, r, theta;
    cout <<"输入直角坐标x,y:";
	cin >> x >> y;
	r = sqrt(x * x + y * y);
	if (x == 0) {
		if (y > 0) {
			theta = pi / 2;
			cout << "(" << r << "," << theta << ")" << "位于y轴";
		}
		else if (y == 0) {
			cout << "r=" << r << "theta取任意角" << "位于原点";
		}
		else theta = -3 * pi / 2;
		cout << "(" << "r" << "," << theta << ")" << "位于y轴";
	}
    if (x > 0) {
		if (y > 0) {
			theta = atan(x / y);
			cout << "(" << r << "," << theta << ")" << " 位于第一象限";
		}
		if (y == 0) {
			cout << "(" << r << "," << 0 << ")" << "位于x轴";
		}
		if(y<0){
			theta = 2 * pi - atan(-x / y);
		    cout << "(" << r << "," << theta << ")" << "位于第四象限";
		}
	}
	if(x<0){
		if (y > 0) {
			theta = pi - atan(-x / y);
			cout << "(" << r << "," << theta << ")" << "位于第二象限";
		}
		if (y ==0) {
			theta = pi;
			cout << "(" << r << "," << theta << ")" << "位于x轴";
		}
		if (y < 0){
			theta = pi + atan(x / y);
			cout << "(" << r << "," << theta << ")" << "位于第三象限";
	    }
	}
}
