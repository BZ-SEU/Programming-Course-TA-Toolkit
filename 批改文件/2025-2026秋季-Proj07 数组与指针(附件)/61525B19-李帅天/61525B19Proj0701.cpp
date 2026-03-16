//开关灯
#include<iostream>

using namespace std;

void Ctrllamp(int* light, int n, int k) {  //定义Ctrllamp函数，实现k个人对n盏灯开关的控制
	for (int i = 1; i < k; i++) {
		for (int j = 1; j < n; j++) {
			if ((j + 1) % (i + 1) == 0) {  //每个人对自己编号整数倍的灯进行控制
				switch (light[j]) {        //这里1表示灯亮，0表示灯暗
				case(1):
					light[j] = 0;
					break;
				case(0):
					light[j] = 1;
					break;
				}
			}
		}
	}
}
void print(int* light, int n) {     //定义print函数，实现输出亮着的灯（即值为1的灯）
	for (int i = 0; i < n; i++) {
		if (light[i]) {
			cout << i + 1 << " ";
		}
	}
}

int main() {
	int n{ 0 }, k{ 0 };
	cout << "请输入灯总数和参加游戏的人数：" << endl;
	cin >> n >> k;
	int* light = new int[n] {0}; //所有灯初始化为0，跳过第一个人（第一个人把所有灯关闭）
	Ctrllamp(light, n, k);       //调用函数控制灯开关
	print(light, n);             //输出亮着的灯的编号
	delete[] light;
}