#include<iostream>
#include<cmath>
using namespace std;
double high(double h, double r, int i) {
	
	if (i == 1) {
		return h * r;//第一次反弹高度
	}
	else {
		return high(h, r, i - 1)*r;//调用自身i-1时的情况算i时的情况，体现递归思想
	}
	
}
int main() {
	double h{ 0 }, r{ 0 }, s{ h };
	int i{ 0 };
	cout << "请输入初始高度，反弹率，反弹的次数：" << endl;
	cin >> h >> r >> i;
	cout << "次数\t总路程\t反弹高度";
	cout << endl;
	double m{ h }, n{ 0 };
	for (int j = 1; j <= i; ++j) {
		n = h;//储存前一次高度
		h = high(m, r, j);
		if (j == 1) { s = n; }//第一次路程只有下落高度
		else {
			s += 2 * n;//第j次等于初始高度加前一次反弹来回。这么来看s应该能加进上面那个递归函数里，可是我不知道怎么返回h*r同时也返回s。二编：现在知道了，但既然已经写完了就先不改了。
		}
		cout << j<<'\t';
		cout << s << '\t' << h << '\t';
		cout << endl;
	}
	return 0;
}
/*我认为递推更好。调用自身耗费比简单的循环更大。*/