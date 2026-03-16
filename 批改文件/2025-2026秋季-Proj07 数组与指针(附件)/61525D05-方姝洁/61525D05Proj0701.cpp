//开关灯

#include<iostream>
using namespace std;

void CtrlLamp(bool IsOn[],int peopleNum,int Lamp) {
	for (int a = 0; a < peopleNum; ++a) {
		int n = a + 1;//第n个人
		for (int b = a; b < Lamp;b+=n) {
			IsOn[b] = !IsOn[b];
		}
	}
}

int main() {
	int Lamp, peopleNum;
	cout << "请分别输入灯和人的数量：" << endl;
	cin >> Lamp >> peopleNum;
	if (Lamp <= 0 || peopleNum <= 0) {
		cout << "数量不可为0或负数" << endl;
		return 1;
	}
	bool* IsOn = new bool[Lamp];
	for (int i = 0; i < Lamp; ++i) {
		IsOn[i] = true;
	}
	CtrlLamp(IsOn, peopleNum, Lamp);
	for (int i = 0; i < Lamp; ++i) {
		if (IsOn[i]) {
			cout << i + 1 << " ";
		}
	}
	cout << endl;
	delete[]IsOn;
}