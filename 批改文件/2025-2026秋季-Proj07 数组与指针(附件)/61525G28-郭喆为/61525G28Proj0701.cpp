#include<iostream>
using namespace std;
void Ctrllamp(int lampNum, int personNum, bool* i) {
	for (int k = 1;k <= lampNum; k++) {
		for (int j = 1; j <= personNum; j++) {
			if (k % j == 0) {
				i[k- 1] = !i[k- 1];
			}
		}
	}
}
int main() {
	int lampNum, personNum;
	cout << "请输入人数:";
	cin >> personNum;
	cout << "请输入灯的数量:";
	cin >> lampNum;
	bool* i  = new bool[lampNum];
	for (int j = 0; j < lampNum; j++) {
		i[j] = true;//初始化
	}
	Ctrllamp(lampNum, personNum, i);
	for (int k = 0; k < lampNum; k++) {
		if (i[k] == true)cout << k + 1 << " ";
	}
}