#include<iostream>
using namespace std;


void ctrllamp(int *arr1, int i, int k) {
	for (int m = 1; m < i+1; m++) {//i为灯泡，k为人数
		for (int n = 1; n <= k; n++) {
			for (int r = 1; r <= i; r++) {
				if (r % n == 0) {
					arr1[r] = (-1) * arr1[r] + 1;
				}
				else {
					continue;
				}
			}
		}
	}
}




int main() {
	cout << "请输入灯泡数量n和人数k：" << endl;
	int n,k;
	cin >> n >> k;
	int* number = new int[n+1];
	for (int i = 1; i < n+1; i++) {
		*(number + i) = 1;
	}
	ctrllamp(number, n, k);
	for (int i = 1; i < n+1; i++) {
		if (*(number + i) == 1) {
			cout << i << " ";
		}
	}
	delete[]number;

	return 0;
}