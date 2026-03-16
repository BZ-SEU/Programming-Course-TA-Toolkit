//直角坐标到极坐标的转换
//完成于10月21号晚自习
//主打的就是一个能跑就行
#include <iostream>
#include <cmath>
#include <iomanip>//精度要求高上这个
using namespace std;

int main() {
	const double PI = acos(-1);
	double x, y, theta = 0, r = 0;
	cout << "请输入点坐标(x , y): ";
	cin >> x >> y;
	if (  ( (fabs(x) - 1e-7 < 0) && (fabs(x) > 0) ) || ( (fabs(y) - 1e-7 < 0) && (fabs(y) > 0) )  ) {		//? 无需fabs(x) > 0，fabs(y) > 0
		//我知道我这个条件写的很迷：在x或y绝对值极小但是不为0时套用科学计数法 (括号太多了可读性不高啊，我加了点空格,应该好看点)
		cout << scientific << setprecision(10);//这里是x y太小时直接上科学计数法(还是精确十位)
	}
	else {
		cout << fixed << setprecision(10); //默认输出精度小数点后10位
	}
	//先判断位置然后再算r theta
	if (x == 0 && y == 0) {//我要当if仙人！
		r = 0;
		theta = 0;
		cout << "该点在原点上" << endl;
	}
	else {
		if (x == 0 && y >= 0) {
			cout << "该点在y轴正半轴上" << endl;
			r = y;
			theta = 90;
		}
		if (x == 0 && y < 0) {
			cout << "该点在y轴负半轴上" << endl;
			r = -y;
			theta = 270;
		}
		if (x >= 0 && y == 0) {
			cout << "该点在x轴正半轴上" << endl;
			r = x;
			theta = 0;
		}
		if (x < 0 && y == 0) {
			cout << "该点在x轴负半轴上" << endl;
			r = -x;
			theta = 180;
		}
		if (x > 0 && y > 0) {
			cout << "该点在第一象限" << endl;
			r = sqrt(x * x + y * y);
			theta = atan2(y, x) * 180 / PI;
		}
		if (x < 0 && y > 0) {
			cout << "该点在第二象限" << endl;
			r = sqrt(x * x + y * y);
			theta = 180 - atan2(y, -x) * 180 / PI;
		}
		if (x < 0 && y < 0) {
			cout << "该点在第三象限" << endl;
			r = sqrt(x * x + y * y);
			theta = atan2(-y, -x) * 180 / PI + 180;
		}
		if (x > 0 && y < 0) {
			cout << "该点在第四象限" << endl;
			r = sqrt(x * x + y * y);
			theta = 360 - atan2(-y, x) * 180 / PI;
		}
	}//长长的else结束
	cout << "该点极坐标系坐标为 ( " << r << " , " << fixed << theta << " )" << endl;//theta不能用科学计数法,用fixed修正
	return 0;
}