#include<iostream>
using namespace std;

void CtrlLamp(int n, int k, bool* lamp_state) {
	for (int person = 1; person <= k; person++) {
		//第person1个人的操作
		for (int lamp = person; lamp <= n; lamp += person) {
			//操作编号为person的倍数的灯
			lamp_state[lamp - 1] = !lamp_state[lamp - 1];
			//开变关，关变开
		}
	}
}

int main() {
	int n, k;
	cout << "请输入灯的总数 n 和参与游戏的人数 k: ";
	cin >> n >> k;

	//用动态数组表示灯的状态
	bool* lamp_state = new bool[n];
	for (int i = 0; i < n; i++) {
		//所有灯的状态全部初始化为开
		lamp_state[i] = true;
	}

	CtrlLamp(n, k, lamp_state);

	cout << "最后开着的灯编号为: ";
	for (int i = 0; i < n; i++) {
		if (lamp_state[i]) {
			cout << (i + 1) << " ";
		}
	}
	cout << endl;

	delete[] lamp_state;

	return 0;
}