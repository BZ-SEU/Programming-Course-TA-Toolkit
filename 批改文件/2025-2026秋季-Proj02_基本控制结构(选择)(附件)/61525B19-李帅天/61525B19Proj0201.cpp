//输入三个数，比较这三个整数的相等情况，输出比较结果
#include <iostream>
using namespace std;

int main() {
	int a, b, c;
	cout << "请输入三个整数 a，b，c: ";
	cin >> a >> b >> c;
	if (a == b && b == c)
		//都相等的情况
		cout << "三个数据都相等: " << a << " == " << b << " == " << c << endl;
	else if (a == b || b == c || a == c) {
		// 部分相等的情况
		if (a == b)
			cout << "a 和 b 相等: " << a << " == " << b << endl;
		if (b == c)
			cout << "b 和 c 相等: " << b << " == " << c << endl;
		if (a == c)
			cout << "a 和 c 相等: " << a << " == " << c << endl;
	}
	else
		//都不相等的情况
		cout << "三个数据互不相等: " << a << " != " << b << " != " << c << endl;
	return 0;
}