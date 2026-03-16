#include<iostream>
#include<iomanip>
using namespace std;

void Primefactor(int n, int j) {
	if (n == 1) {
		return;
	}
	if (n % j != 0) {
		Primefactor(n, j + 1);
		
	}
	else {
		cout << setw(5) << j;
		Primefactor(n / j, j);
	}
}

int main() {
	cout << "请输入一个数字求质因子:" << endl;
	int n;
	int j = 2;


	int arr[5] = { 1,29,78,224,323 };
	for (int i = 0; i < 5; i++) {
		cout << arr[i] << ":";
		Primefactor(arr[i], j);
		cout << endl;
	}
	return 0;
}