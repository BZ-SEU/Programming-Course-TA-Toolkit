#include<iostream>
using namespace std;
void Ctrllamp(int n, int k, bool on[]) {
	for (int i = 1; i <= n; i++) {
		on[i - 1] = 1;
	}
	for (int i = 1; i <= k; i++) {
		for (int j = 1; j <= n; j++) {
			if (i * j <= n) {
				if (on[i * j - 1] == 1) {
					on[i * j - 1] = 0;
				}
				else on[i * j - 1] = 1;
			}
		}
	}
}
int main() {
	int n, k;
	cout << "enter lamp number n and people number k:" << endl;
	cin >> n >> k;
	bool* on = new bool[n];
	Ctrllamp(n, k, on);
	for (int i = 0; i < n; i++) {
		if (on[i] == 1) {
			cout << i + 1 << " ";
		}
	}
	delete[] on;
	return 0;
}