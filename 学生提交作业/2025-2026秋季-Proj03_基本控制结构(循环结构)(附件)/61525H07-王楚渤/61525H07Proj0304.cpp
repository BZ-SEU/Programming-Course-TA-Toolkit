#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	unsigned long long arr1[18];
	unsigned long long i, a=1, b=1,c=0;
	arr1[0] = 1;
	arr1[1] = 1;
	for (i = 2;i <= 17;i++) {
		arr1[i] = arr1[i - 1] + arr1[i - 2];
	}

	for (int j = 2;j < i;j++) {
		c = a;
		a = arr1[j-1] * a;
		b = arr1[j-1] * b + arr1[j] * c;
		cout << setw(30) << b-a << '/' << a << '\t';
		if (j % 2 != 0) cout << endl;
	}
	
}