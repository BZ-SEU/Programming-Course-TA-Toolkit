//递推法求解小球反弹问题
#include<iostream>
#include<iomanip>
using namespace std;
void high(double h, double r, int i) {//定义函数，计算并输出反弹次数、总路程和反弹高度
	double s = h;//初始高度（初始高度只走一遍
	double _h = h * r;//反弹高度
	for (int count = 1;  count <= i;count++) {
		_h = h * r;
		cout << setw(5) << count << setw(10) << s << setw(10) << _h << '\n';
		h = _h;//递推迭代
		s += 2 * h;//总路程（后续反弹高度走两遍）
	}
}
int main() {
	double h; double r; int i;
	cout << "请输入小球初始高度、反弹率和反弹的次数:"<<'\n';
	cin >> h >> r >> i;
	cout << setw(5) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << '\n';//打印表头
	high(h,r,i);//输出所求量
}