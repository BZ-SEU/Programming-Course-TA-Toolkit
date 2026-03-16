//开关灯
#include<iostream>
using namespace std;

void Ctrllamp(int lamp[],int n,int k) {
	for (int i=0; i < n; i++) {
		lamp[i] = 1;
	}
	for (int j = 1; j <= k; j++) {
		for (int i = 1; i <= n; i++) {
			if (i % j == 0) {
				lamp[i-1] = -lamp[i-1];
			}
		}
	}
}

int main() {
	int n,k;
	cout << "输入灯总数n和参加人数k：" << endl;
	cin >> n >> k;
	int* lamp = new int[n];
	Ctrllamp(lamp, n, k);
	for (int i = 0; i < n; i++) {
		if (lamp[i] == 1) {
			cout << i + 1 << " ";
		}
	}
	delete[] lamp;
}