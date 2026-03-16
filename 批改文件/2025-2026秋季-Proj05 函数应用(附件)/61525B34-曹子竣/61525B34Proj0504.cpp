#include<iostream>
#include<iomanip>
using namespace std;
void Primefactor(int n, int f) {
	if (n == 1) {
		return;
	}
	if (n % f == 0) {
		cout << setw(4) << f;
		Primefactor(n / f, f);
	}
	else {
		Primefactor(n, f + 1);//哇靠酷毙了
	}
}
int main() {
	int arr[]{ 1,29,78,224,323 };
	for (int i = 1; i <= 5; i++) {
		cout << setw(4)<<arr[i - 1] << ":";
		Primefactor(arr[i - 1], 2);
		cout << endl;
	}
}
//a)不需要，因为质数只会被本身和1整除，而判断都是从2开始的，输出的一定都是质数
//b)第一项只输出本体，后面每一项输出时都在前面加上“*”