#include<iostream>
using namespace std;
int main() {
	int a, b, c;
	int count = 0;
	cin >> a >> b >> c;
	if (a == b)
		count = count + 1;
	else count = count;
	if (a == c)
		count = count + 1;
	else count = count;
	if (count == 0)
		cout << "三个整数都不相等" << endl;
	if (count == 1)
		cout << "三个整数的其中两个相等" << endl;
	if (count == 2)
		cout << "三个整数都相等" << endl;

	return 0;
}