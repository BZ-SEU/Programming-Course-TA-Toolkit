#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	double h, r;
	int n;
	cout << "请输入初始高度，反弹率和反弹次数" << endl;
	cin >> h >> r >> n;
	cout << "次数\t总路程\t\t反弹高度" << endl;
	double s = 0;//总路程
	double h_now=h;//当前高度
	for (int i = 1; i <= n; i++) {
		if (i == 1) {
			s = h;
		}
		else {
			s += 2 * h_now;
		}
		h_now *= r;
		cout << i << "\t" << fixed << setprecision(2) << s << setw(2) << h_now << endl;
	}
	return 0;
}
/*递推法设计思想：从初始条件出发，由前一个状态推出后一个状态，逐次循环推导后续状态。
对于本题：当前高度乘反弹率等于下次高度，以此递推。
关于本题，递推法更好。因为效率高，代码简洁，不会出现递归深度过大的问题*/