//递推法
//求小球下落反弹经过的总路程和每次反弹高度
#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i);
int main()
{
	double h, r, s;
	int i;
	cout << "请输入小球初始高度、反弹率、反弹的次数:" << endl;
	cin >> h >> r >> i;
	cout << setw(5) << "次数" << setw(10) << "总路程" << setw(15) << "反弹高度" << endl;
	for (int j = 0; j < i; j++) {
		s = (j == 0) ? h : s + 2 * high(h, r, j);
		cout << setw(5) << j + 1 << setw(10) << s << setw(12) << high(h, r, j + 1) << endl;
	}
	return 0;
}
double high(double h, double r, int i)
{
	double h_;
	for (int j = 0; j < i; j++)
	{
		h_ = h * r;
		h = h_;
	}
	return h;
}
/*递推算法的设计思想:
* 在自定义函数值递推计算反弹高度并返回
* 在主函数中利用循环算法输出反弹次数并计算总路程
*/

