//递归法求解小球反弹问题
#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i) {//定义函数，计算并输出反弹次数、总路程和反弹高度
	h = h * r;
	if (i == 1)
		return h;//递归终止条件
	else
		h = high(h, r, i - 1);
}
int main() {
	double h; double r; int i;
	cout << "请输入小球初始高度、反弹率和反弹的次数:" << '\n';
	cin >> h >> r >> i;
	cout << setw(5) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << '\n';//打印表头
	double s = h;
	for (int count = 1; count <= i; count++) {
		cout << setw(5) << count << setw(10) << s << setw(10) << high(h, r, count) << '\n';
		s += 2 * high(h, r, count);//总路程（这里就简单点用迭代了）
	}
}
/*我认为，递推算法相对较好
以反弹高度计算为例：
递推时，每次的高度都基于上次的高度进行计算，即得到每个数据需计算一次；
而递归时，每次的高度都要从初始高度开始计算，计算次数随反弹次数的增加而增加，效率较低*/