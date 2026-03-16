//比较三个整数的相等情况

#include<iostream>
#include<cstring>
using namespace std;


int main() {
	int a, b, c;
	cout << "Please input the numbers:" << endl; // 怎么中英文混杂
	cin >> a >> b >> c;
	if (a==b) {
		if (a==c) cout << "三数相等" << endl;
		else cout << "1,2相等" << endl;
	}
	else if (a==c) cout << "1,3相等" << endl;
		else if (b==c) cout << "2,3相等" << endl;
		else cout << "都不相等" << endl;
	return 0;
}


