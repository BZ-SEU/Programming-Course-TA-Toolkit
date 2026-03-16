//动态数组实现k个人对n盏灯的开关控制
#include<iostream>
using namespace std;

void Ctrllamp(bool *open,int k,int n);

int main() {

	int k=0, n=0;
	cout << "请依次输入参加灯总数n和游戏的人数k："<<endl;
	cin >> n >> k;
	bool* open = new bool[n];//表示灯的状态
	
	//初始化灯为全开
	for (int i = 0; i < n; i++) {
		*(open + i) = true;
	}
	Ctrllamp(open, k, n);
	//控制输出
	cout << "亮的灯的编号为："<<endl;
	for (int i = 0; i < n; i++) {
		if (open[i])
			cout << i+1 << '\t';
	}
	delete[] open;
	return 0;
}
void Ctrllamp(bool* open,int k,int n) {
	for (int i = 1; i <= k; i++) 
		for (int j = i; j <= n; j++) 
			if (j % i == 0)	*(open + j - 1) = !*(open + j - 1);
}