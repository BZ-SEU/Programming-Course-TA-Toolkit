#include<iostream>
#include<iomanip>;
using namespace std;
int main() {
	double h, r;
	int i;
	cout << "请输入初始高度、反弹率、反弹次数" << endl;
	cin >> h >> r >> i;
	int n = i;
	double s = h;
	double h1 = 0;
	cout << setw(8) << "次数" << setw(12) << "总路程" << setw(12) << "反弹高度" << endl;
	for(i;i>0;i--){
		s += 2 * h1;
		h *= r;
		h1 = h;
		cout << setw(8) << n - i + 1 << setw(12) << s << setw(12) << h << endl;
	}
}//我使用了循环结构实现递推，在已有值基础上进行运算，简便且迅速。