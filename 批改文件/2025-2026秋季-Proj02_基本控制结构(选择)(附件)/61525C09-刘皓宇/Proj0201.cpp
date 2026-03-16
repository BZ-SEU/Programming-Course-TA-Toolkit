#include<iostream>
using namespace std;
int main(){
	int num1,num2,num3;
	cout << "请输入三个整数：";
	cin >> num1 >> num2 >> num3;
	if (num1 == num2) {
		if (num2 == num3)
			cout << "这三个数全部相等";
		else cout << "只有前两个数相等";
	}
	else if (num1 == num3)
		cout << "只有第一个和第三个数相等";
	else if (num2 == num3)
		cout << "只有后两个数相等";
	else cout << "这三个数全部不相等";
         
}