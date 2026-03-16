#include<iostream>
#include<iomanip>
#include<cmath>
using namespace std;

void Primefactor(int n, int j) {
	while (n % 2 == 0) {
		cout << setw(6) << 2;
		n = n / 2;
	}
	j = 3;
	bool s;
	while (n > 1) {
		while (j <= n) {
			if (n % j == 0) {
				cout << setw(6) << j;
				break;
			}
			j = j + 2;
		}
		n = n / j;
	}
}
int main() {
	int i=0;
	int arr[5] = { 2,29,78,224,323 };
	while (i < 5) {
		cout <<setw(5)<< arr[i] << ":";
		Primefactor(arr[i], 2);
		i++;
		cout << endl;
	}
}//不需要。素数一经出现就被除去，因此不可能出现排在素数之后的合数被选中情况
//增加判断语句，在第十九行增添cout<<"*";使得每一位数后面加乘号但最后一位数后面不加乘号
