//递归法从小到大求正整数n的质因子
#include<iostream>
#include<iomanip>
using namespace std;
void Primefactor(int n, int j);
int main() {
	int arr[5] = { 1,29,78,224,323 };
	for (int i = 0; i < 5; i++) {
		cout <<setw(5)<< arr[i] << ":" ;
		Primefactor(arr[i], 2);
		//cout<<'\b';
		cout << endl;
	}

	return 0;
}
void Primefactor(int n, int j) {
	if (n == 1) {
		return;
	}
	if (n % j == 0) {
		cout <<setw(5)<< j ;
		//cout << setw(5) << j<<"*";
		Primefactor(n / j, j);
	}
	else
		Primefactor(n , j+1);
}
/*
* a)不需要。由于在计算过程中通过n/j去除了质因数，后续当j增加变成合数时，n不能整除j，因此只能求出质因子
* b) 见L11,L23，在之前输出质因子的语句后增加输出*，在主函数中最后输出退格
*/