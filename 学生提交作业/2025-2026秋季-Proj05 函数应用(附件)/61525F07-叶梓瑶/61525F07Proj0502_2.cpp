//递归法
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
	if (i == 1)
		return h * r;
	else
		return high(h, r, i - 1)*r;
}
/*递归算法的设计思想:
*反弹次数i=1时返回初始高度*反弹率r
* 反弹次数i大于一，返回i-1时函数的返回值*反弹率r
* 我认为递推算法好，不用反复调用函数，效率高
*/

