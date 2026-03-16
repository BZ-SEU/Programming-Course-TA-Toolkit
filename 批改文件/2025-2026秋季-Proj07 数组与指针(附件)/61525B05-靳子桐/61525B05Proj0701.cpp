#include<iostream>
using namespace std;
void Ctrllamp(bool* lights, int n, int k) {
	for (int i = 0; i < n; i++) {
		lights[i] = false;
	}
	for (int person = 2; person <= k; person++) {
		for (int lamp = 0; lamp < n; lamp++) {
			if ((lamp + 1) % person == 0) {
				lights[lamp] = !lights[lamp];
			}
		}
	}
}
int main() {
	int n, k;
	cout << "请输入灯总数n与人数k，中间用空格分隔：";
	cin >> n >> k;

	bool* lights = new bool[n];
	Ctrllamp(lights, n, k);

	cout << "开着的灯的编号: ";
	bool first = true;
	for (int i = 0; i < n; i++) {
		if (lights[i]) {
			if (!first) {
				cout << " ";
			}
			cout << (i + 1);
			first = false;
		}
	}
	cout << endl;
	delete[] lights;

	return 0;
}