#include<iostream>
#include<cmath>
using namespace std;

void Primefactor(int n, int j) {
	if (n == 1) {
		return ;
	}
	else {
		if (j <= n) {	
			if (n % j == 0) {
				if (j != n) {
					cout << j << "*";
				}
				else {
					cout << j;
				}
				Primefactor(n / j, j);
			}
			else {
				Primefactor(n, j + 1);
			}
		}
	}
}
int main() {
	int arr[] = { 1,29,78,224,323 };
	for (int i = 0; i < 5; i++) {
		cout << arr[i] << ":  " << "\t";
		Primefactor(arr[i], 2);
		cout << endl;
	}
}
//a)没有必要，因为j是通过不断加1得到的，如果有合数，则一定可以分解成两个比它小的素数之积，j不可能加到这个合数
//b)已改 
