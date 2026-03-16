#include <iostream>
using namespace std;
double TotalDistance = 0;
int n = 0;
//I can't understand why I must need to using these 3 parameters.It's not enough.And as the resualt,I need global varibles to count the number of runging times of the function. 
double high(double h, double r, int i) {
	if (n - i <= 0) {
		return 0;
	}
	TotalDistance += h;
	i++;
	cout<<i<<"\t" << TotalDistance<<"\t";
	h = h * r;
	TotalDistance += h;
	cout << h << endl;
	high(h, r, i);

	return 0;
}
int main() {
	double h, r;
	cout << "请输入初始高（米）、反弹率和反弹次数：" << endl;
	cin >> h >> r >> n;
	cout << "次数\t" << "总路程\t" << "反弹高度" << endl;
	high(h, r, 0);
	return 0;
}