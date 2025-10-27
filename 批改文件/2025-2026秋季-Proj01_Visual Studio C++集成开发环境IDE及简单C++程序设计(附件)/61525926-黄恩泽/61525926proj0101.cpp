#include <iostream>
using namespace std;

int main() {
	int a, b, t;
	cout<< "输入a, b:";
	cin >> a >> b;
    t = a;  
	a = b;
	b = t;
	cout << "a: " << a << "  b: " << b << endl;
	return 0;
} // 其实这道题不用交。