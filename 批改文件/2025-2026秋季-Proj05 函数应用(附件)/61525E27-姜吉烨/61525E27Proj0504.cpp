//利用递归的方法来求出一个数所有的质因子
#include<iostream>
using namespace std;
void Primefactor(int n, int j);
int main() {
	int arr[5] = { 1,29,78,224,323 };
	for (int i = 0; i <= 4; i++) {
		cout << arr[i] << ":";
		Primefactor(arr[i], 2);
		cout << endl;
	}
	return 0;
}
void Primefactor(int n, int j) {
	if (n == 1) {
		return;
	}
	if (n % j == 0) {
		cout << j << " ";
		Primefactor(n / j, j);
	}
	else {
		Primefactor(n, j + 1);
	}
}
//不需要添加判断素数的式子，比如当它经过了2的整除之后是不会被2的其他
//倍数给整除的，所以不用判断素数

//可以在输出时在j的前面添加<<"*"，并且第一个质因子不输出符号