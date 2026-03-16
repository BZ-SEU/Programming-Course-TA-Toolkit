#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	char x;
	cin >> x;
	int num = static_cast<int>(x);
	if (num >= 97) {
		num -= 32;
		x = static_cast<char>(num);
	}
	
	
	int i, j, l, m, n,h,p;
	n = num - 64;
	for (i = 1; i <= n; i++) {
		l = 64 + i;
		
		for (j = 1; j <= n - i; j++) {
			cout << " ";
		}
		for (j = n - i + 1; j <= n; j++) {
			char k = static_cast<char>(l);
			cout << "" << k << " ";
		}
		cout << endl;
	}
	for (m = 1; m <= n - 1; m++) {
		h = num - m;
		for (p = 1;p <= m; p++) {
			cout << " ";

		}
		for (p = m + 1; p <= n; p++) {
			char s = static_cast<char>(h);
			cout << "" << s << " ";
		}
		cout<<endl;
	}

	
}