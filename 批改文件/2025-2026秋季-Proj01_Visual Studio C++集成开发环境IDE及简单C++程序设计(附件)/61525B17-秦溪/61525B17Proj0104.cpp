#include<iostream>
using namespace std;

int main() {
	int x,y;
	cout << "input x,y:";
	cin >> x >> y;
		if (x > y) // 这里为什么要缩进
			cout << "The second integer is smaller, with a value of" << y << endl;
		else
			cout << "The first integer is smaller,with a value of" << x << endl;
		return 0;
}