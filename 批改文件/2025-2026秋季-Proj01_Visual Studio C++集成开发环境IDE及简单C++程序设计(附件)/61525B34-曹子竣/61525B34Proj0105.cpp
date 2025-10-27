#include<iostream>
using namespace std;
int main() {
	float les1, les2, les3, les4, les5, ave; // 这个变量命名不错。
	cout << "请依次输入成绩，唱歌，跳舞，Rap,篮球，Music:";
	cin >> les1 >> les2 >> les3 >> les4 >> les5;
	ave = (les1 + les2 + les3 + les4 + les5) / 5;
	cout << "你的平均成绩是:" << ave << endl;
	return 0;


}