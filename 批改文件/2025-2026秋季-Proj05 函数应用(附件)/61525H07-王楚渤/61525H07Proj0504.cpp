#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
bool isprime(int i) {
	if (i == 1) return false;
	if (i == 2) return true;
	if (i % 2 == 0) return false;
	for (int k = 3;k <= sqrt(i);k += 2) {
		if (i % k == 0) return false;
	}
	return true;//我自己增加了判断素数的函数，认为这样可以简少设计递归程序时的思考量
}
void Primefactor(int n, int j) {
	for (j;j <= n;j++) {
		if (n % j == 0 && isprime(j)) {
			cout << setw(6) << j;
			return Primefactor(n / j, j);
		}
	}
	cout << endl;
}
int main() {
	int arr[] = { 1,2,26,124 };
	for (int i = 0;i <= 3;i++) {
		cout << setw(4) << arr[i] << ':';//要想以乘法形式输出，把输出中的部分setw改成*即可
		Primefactor(arr[i], 2);
	}
}