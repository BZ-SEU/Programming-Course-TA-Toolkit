//比较三个整数的相等情况
#include <iostream>
using namespace std;

int main() {
	int a, b, c;
	cout << "请输入a,b,c:";
	cin >> a >> b >> c;
	if (a == b == c)		//? 逻辑表达式错误，注意与数学表达式的区别
		cout << "三个整数相等";     //三个数相等
	else {
		if (a != b and a != c and b != c)
			cout << "三个整数都不相等";     //三个数都不相等
		else {
			if (a == b)                    //只有两个数相等的三种情况
				cout << "只有a,b相等";
			else {
				if (a == c)
					cout << "只有a,c相等";
				else
					cout << "只有b,c相等";
			}
		}
	}
	return 0;
}