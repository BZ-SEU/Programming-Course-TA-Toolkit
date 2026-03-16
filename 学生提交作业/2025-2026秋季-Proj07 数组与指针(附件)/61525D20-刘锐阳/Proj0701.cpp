#include<iostream>
#include<iomanip>
using namespace std;
void ctrllamp(int*& arr,int &n,int &k) {
	arr = new int[n];
	for (int i = 0; i < n; i++) {
		arr[i] = 1;//用1表示开启，-1表示关闭
	}
	for (int j = 1; j <= k; j++) {
		for (int l = 1; l <= n; l++) {
			if (l % j == 0 && l/j>=1) {
				arr[l - 1] = (-1) * arr[l - 1];
			}
		}
	}
}
int main() {
	int n, k;
	while (true) {
		cout << "请输入灯的总数和人的总数（人的总数小于灯数）：";
		cin >> n >> k;
		if (k <= n) {
			break;
		}
		if (k > n) {
			cout << "错误！请重新输入" << endl;
		}
	}
	int* arr = nullptr;
	ctrllamp(arr, n, k);
	cout << "亮的灯的编号为：";
	for (int i = 0; i < n; i++) {
		if (arr[i] == 1) {
			cout << i + 1 << setw(2);
		}
	}
	delete[]arr;
	arr = nullptr;
	return 0;
}