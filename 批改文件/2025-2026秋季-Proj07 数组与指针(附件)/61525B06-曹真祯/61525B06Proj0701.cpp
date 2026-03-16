#include <iostream>
using namespace std;

void Ctrllamp(int lights[], int n, int k) {
	for (int i = 2; i <= k; i++) {
		for (int j = i - 1; j < n; j += i) {
			lights[j] = 1 - lights[j];
		}
	}
}

int main() {
	int n = 0;
	int k = 0;

	cout << "请输入灯总数n和参加游戏的人数k：";
	cin >> n >> k;

	int* lights = new int[n];
	for (int i = 0; i < n; i++) {
		lights[i] = 0;
	}

	Ctrllamp(lights, n, k);

	cout << "开着的灯编号：";
	for (int j = 0; j < n; j++) {
		if (lights[j] == 1) {
			cout << j + 1 << " ";
		}
	}

	cout << endl;
	delete[] lights;

	return 0;
}