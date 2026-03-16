#include<iostream>
using namespace std;
void ctrllamp(int* a, int k, int n) {
	for (int i = 1;i <= k;i++) {
		for (int j = i;j <= n;j++) {
			if (j % i == 0) a[j-1]+=1;
		}
	}
}
int main() {
	int n = 0,k = 0;
	cin >> n >> k;
	int* a = nullptr;
	a = new int[n] {};
	if (!a) {
		cout << "ÄÚ´æ·ÖÅäÊ§°Ü";
		exit(1);
	}
	ctrllamp(a, k, n);
	for (int i = 0;i <= n-1;i++) {
		if(a[i] % 2 == 0) cout << i+1 << '\t';
	}
	delete[] a;
}