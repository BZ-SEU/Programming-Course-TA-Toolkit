#include<iostream>
using namespace std;
void Ctrllamp(bool* &a,int n, int k) {
	a = new bool[n];
	for (int i = 0; i < n; i++) {
		a[i] = true;//初始化所有灯都是开的以保证第一个人把所有灯都关上
	}
	for (int i = 1; i <=k; i++) {
		for (int j = 0; j < n; j++) {
			if ((j+1) % i == 0) {
				a[j] = !a[j];
			}
		}
	}
}
int main() {
	int n{ 0 }, k{ 0 };
	bool* a = nullptr;
	cout << "请输入灯的总数和参加游戏的人数：";
	cin >> n >> k;
	Ctrllamp(a,n,k);
	for (int i=0; i < n; i++) {
		if (a[i]) {
			cout << (i+1) << "\t";
		}
	}
	delete[]a;
	return 0;
}