#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
int main() {
	int x, y,theta,value1;
	const double PI = acos(-1);
	cout << "请输入直角坐标下的横纵坐标" << endl;
	cin >> x >> y;
	double r = sqrt(x * x + y * y);
	if (x == 0 and y == 0) {//原点的情况
		cout << "转换为极坐标是" << "(" << 0 << "," << 0 << ")" <<" "<<"原点"<< endl;
	}else if (x == 0 and y!=0) {//在y轴的情况
		if (y > 0) {
			cout << "转换为极坐标是" << "(" << r << "," <<  90 << ")"  <<" " << "在y正半轴上" << endl;

		}
		else {
			cout << "转换为极坐标是" << "(" << r << "," <<  270 << ")"  <<" " << "在y负半轴上" << endl;
		}
	}
	else if (y == 0 and x != 0) {//在x轴的情况
		if (x>0) {
			cout << "转换为极坐标是" << "(" << r << "," <<  0 << ")"  <<" " <<"在x正半轴上" << endl;
		}
		else {
			cout << "转换为极坐标是" << "(" << r << "," << 180 << ")"  << " " <<"在x负半轴上" << endl;
		}
	}
	else if(x>0){//各个象限的情况
		double value1 = atan(double(y) / x);
		double theta = fmod(double(360) / 2 / PI * value1 + 360 ,360);
		if (y < 0) {
			cout << "转换为极坐标是" << "(" << setprecision(10) << r << "," << setprecision(10) << theta << ")" <<" " <<"在第四象限" << endl;
		}
		else {
			cout << "转换为极坐标是" << "(" << setprecision(10) << r << "," << setprecision(10) << theta << ")" << " " <<"在第一象限" << endl;
		}
	}
	else{ 
		double value1 = atan(double(y) / x);
		double theta = double(360) / 2 / PI * value1+180;
		if (y > 0) {
			cout << "转换为极坐标是" << "(" << setprecision(10) << r << "," << setprecision(10) << theta << ")" << " " <<"在第二象限" << endl;
		}
		else {
			cout << "转换为极坐标是" << "(" << setprecision(10) << r << "," << setprecision(10) << theta << ")" << " " << "在第三象限" << endl;
		}

	}
	return 0;
}