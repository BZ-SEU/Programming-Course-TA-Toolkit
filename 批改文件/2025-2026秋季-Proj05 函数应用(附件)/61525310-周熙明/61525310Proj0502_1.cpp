#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	double r, h; int i;
	cout << "输入初始高度、反弹率、反弹次数：" << endl;
	cin >> h >> r >> i;
	if (h <= 0 || r < 0 || r>1 || i <= 0) {
		cout << "不合法数据!"; // 有不合法数据的提示，很好
		return 0;
	}
	cout << "次数" << "      " << "总路程" << "      " << "反弹高度" << endl;
	double s = -h, hs = h;
	int t = 1;
	while (t <= i) {
		s = 2 * hs + s;
		hs = hs * r;
		cout << setw(4) << t << "      " << setw(6) << s << "      " << setw(8) << hs << endl;
		t++;
	}
}/*递推法由while循环逐步做除法得到所有反弹高度
 递归法对每一次反弹单独使用函数计算反弹高度
 当对于所有次反弹都需要输出，递推法好
 对于单独输出某次结果时，递归法好
 在内存紧张时递归合适，算力紧张时递推合适*/