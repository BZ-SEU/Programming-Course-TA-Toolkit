#include<iostream>
#include <iomanip>
using namespace std;
int main() {
	//쳲�����
	double f[20], sum = 0;
	f[0] = 1;
	f[1] = 1;
	for (int i = 1; i <= 18; ++i) {
		f[i + 1] = f[i] + f[i - 1];
	}
	//����
	int i = 1;
	while (i <= 18) {
		sum = f[i + 1] / f[i] + sum;
		cout << setw(10) << sum;
		++i;
		if ((i - 1) % 6 == 0)
			cout << endl;
	}
}