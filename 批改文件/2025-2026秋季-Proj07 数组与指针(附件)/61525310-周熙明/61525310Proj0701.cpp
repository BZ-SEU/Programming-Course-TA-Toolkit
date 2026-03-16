#include<iostream>
#include<iomanip>
using namespace std;

void create(int *&a, int n) {
	a = new int [n];
	for (int i = 0; i < n; i++)
		a[i] = 1;
}
void Ctrllamp(int *&a,int n,int num) {
	for (int i = 0; i < n; i++) {
		if ((i + 1) % num == 0)
			a[i]=-1*a[i];
	}
}
int main() {
	int n, k;
	cout << "Numbers of the lamps and people" << endl;
	while (true) {
		cin >> n >> k;
		if (n > 0 && k > 0)
			break;
		else {
			cin.clear();
			// cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 这一句话报错了！
			cout << endl << "Illegal numbers,please re-enter them";
		}
	}
		int* a = nullptr;
		create(a, n);
		for (int i = 1; i <= k; i++)
			Ctrllamp(a,n ,i);
		for (int j = 0; j < n; j++) {
			if (a[j] == 1)
				cout << setw(5) << left << j + 1;

		}
		delete[]a;
}