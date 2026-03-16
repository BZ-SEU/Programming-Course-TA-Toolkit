#include <iostream>
#include <iomanip>
using namespace std;
void Ctrllamp(int n,int k,int arr[]);

int main() {
	cout << "请输入灯总数n和参加游戏的人数k" << endl;
	int n, k;
	cin >> n >> k;
	if (n < 1) {
		cout << "数据错误！" << endl;         //增强代码健壮性
		return 1;
	}
	
	int* arr = new int[n];
	Ctrllamp(n, k, arr);
	for (int i = 0; i < n; i++) {
		if (arr[i] == 1)
			cout << i + 1 << setw(3);
	}
	delete[] arr;
	return 0;
}

void Ctrllamp(int n, int k, int arr[]) {
	for (int i = 0; i < n; i++) {                  //第一个人的操作
		arr[i] = 0;
	}
	for (int i = 2; i <= k; i++) {
		for (int j = 0; j < n; j++) {
			if ((j + 1) % i == 0)
				arr[j] = 1;
		}
	}
}