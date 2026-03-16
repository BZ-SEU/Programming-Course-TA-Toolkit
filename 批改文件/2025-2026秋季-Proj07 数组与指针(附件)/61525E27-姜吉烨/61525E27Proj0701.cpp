#include<iostream>

using namespace std;

void Ctrllamp(int* lamps, int n, int k);
int main() {
	int n, k;
	cout << "请输入灯的总数和参加游戏的人数：";
	cin >> n >> k;
	int* lamps = new int[n] {};
	Ctrllamp(lamps, n, k);
	for (int i = 0; i < n; i++) {
		if (lamps[i] == 1) {
			cout << i + 1 << "  ";
		}
	}
}

void Ctrllamp(int* lamps, int n, int k) {
	for (int i = 0; i < n; i++) {
		lamps[i] = 1;
	}
	for (int i = 1; i <= k; i++) {
		for (int j = 1; j <=n; j++) {
			if (j % i == 0) {
				lamps[j - 1] = -lamps[j - 1];
			}
		}
	}
}