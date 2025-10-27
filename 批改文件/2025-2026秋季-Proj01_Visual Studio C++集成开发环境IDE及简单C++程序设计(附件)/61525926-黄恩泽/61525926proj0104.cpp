#include <iostream>
using namespace std;

int main() {
	int x, y;
	cout << "输入x,y:";
	cin >> x >> y;
	if (x > y)
		cout << "最小的是：" << y << endl;
	else
		cout << "最小的是：" << x << endl;
	return 0;
}