#include<iostream>
using namespace std;
int* Ctrllamp(int n,int k) {
	int* lamp = new int[n];
	for (int i = 0; i < n; i++) {
		lamp[i] = 1; // 初始化所有灯为关闭状态
	}
	for (int i = 1; i <= k; i++) {
		for (int j = i; j <= n; j++) {
			if (j % i == 0) {
				lamp[j - 1] = 1 - lamp[j - 1]; // 切换灯的状态
			}
		}
	}
	return lamp;
}

int main() {
	cout << "请输入灯的总数和参加游戏的人数：" << endl;
	int n, k;
	cin >> n >> k;
	for (int l = 1; l <= k; l++) {
		int* lamp2 = Ctrllamp(n, l);
		cout << n << "盏灯，第" << l << "个人操作后，亮着的灯有：";
		for (int i = 0; i < n; i++) {
			if (lamp2[i] == 1) {
				cout <<  i + 1 << " ";
			}
		}
		cout << endl;
		delete[] lamp2;
	}
}