#include<iostream>
#include<ctime>
#include<iomanip>
using namespace std;
int main() {
	const int n = 18;
	double  arr[n];
	double a=2 , b = 1,t=0,sum=0;
	for (int i = 0;i<n ; ++i) {
		t = a / b;
		a = a + b;
		b = a - b;
		sum += t;
		arr[i] = sum;
	}
	for (int i = 0; i < n; i++) {
		cout << fixed << setprecision(6) << setw(12) << arr[i];
		if ((i + 1) % 6 == 0) {
			cout << endl;
		}
	}
	return 0;
}