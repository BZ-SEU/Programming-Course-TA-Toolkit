//比较三个数的相等情况
#include<iostream>
using namespace std;

int main() {
	int a, b, c;
	cout << "a的值： " << "b的值： " << "c的值： ";
	cin >> a >> b >> c;
	if (a == b && a==c)cout << "三个数都相等";
	else if (a == b && a != b)cout << "a与b相等";	//？ a!=b ?
	else if (a == c && a != b)cout << "a与c相等";
	else if (b == c && a != b)cout << "b与c相等";
	else cout << "三个数都不相等";
}