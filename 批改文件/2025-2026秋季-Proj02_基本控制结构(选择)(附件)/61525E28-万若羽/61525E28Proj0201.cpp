#include<iostream>
#include<cmath>
using namespace std;
int main(){
	int x1, x2, x3;
	cout << "请输入三个整数:";
	cin>>x1 >> x2 >> x3;
	if (x1 == x2 && x1 == x3) {
		cout << "三个数都相等";
	}
	else if (x1 == x2 && x1 != x3) {
		cout << "1和2相等";
	}
	else if (x1 == x3 && x1 != x2) {
		cout << "1和3相等";
	}
	else if (x2 == x3 && x2 != x1) {
		cout << "2和3相等";
	}
	else cout << "三个数都不相等";
	return 0;
}