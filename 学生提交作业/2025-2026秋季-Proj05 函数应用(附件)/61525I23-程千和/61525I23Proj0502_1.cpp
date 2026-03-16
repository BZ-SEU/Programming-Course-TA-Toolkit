#include <iostream>
using namespace std;
int n = 0;//Total bouncing times.
//I can't understand why i need to use the parameter i -- the current bouncing counter , rather than the total bouncing number.
//Terrible homework question design! Terrible function prototype! I can't understand!
double high(double h, double r, int i) {
	double CurrentHeight = h;
	double TotalDistance = 0;
	cout << "次数\t" << "总路程\t" << "反弹高度" << endl;
	for (; i < n; i++) {
		TotalDistance += CurrentHeight;
		CurrentHeight = CurrentHeight * r;

		cout << i + 1 << "\t" << TotalDistance << "\t" << CurrentHeight << endl;
		TotalDistance += CurrentHeight;
	}
	return 0;
}
int main() {
	double h, r;
	cout << "请输入初始高（米）、反弹率和反弹次数：" << endl;
	cin >> h >> r >> n;
	high(h, r, 0);
	return 0;
}