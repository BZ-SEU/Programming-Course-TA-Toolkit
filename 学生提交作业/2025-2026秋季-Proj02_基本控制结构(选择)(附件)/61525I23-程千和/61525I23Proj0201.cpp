#include <iostream>
int main() {
	using namespace std;
	int a, b, c;
	cout << "please input a b c";
	cin >> a >> b >> c;
	if ((a == b) && (a == c)) {
		cout << "a=b=c";
		return 0;
	}
	if (a == b) {
		cout << "a=b   !=c";
		return 0;
	}
	if (a == c) {
		cout << "a=c   !=b";
		return 0;
	}
	if (b == c) {
		cout << "b=c   !=a";
		return 0;
	}
	cout << "They are different.";
	return 0;

}