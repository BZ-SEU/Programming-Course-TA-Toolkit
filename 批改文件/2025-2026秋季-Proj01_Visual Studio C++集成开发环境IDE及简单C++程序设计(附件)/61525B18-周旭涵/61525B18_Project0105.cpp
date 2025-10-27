#include<iostream>
using namespace std;
int main()
{
	int scorearr[5]; // 你是我目前发现的第一个用数组的，非常好
	int m = 0;
	for (int i = 0; i < 5; i++) // 循环语句，棒
	{
		cout << "请输入第" << i+1 << "门成绩" << endl;
		cin >> scorearr[i];
		m = m + scorearr[i];
	}
	double average = m / 5; // 这里m是int类型，5也是int类型，会发生整除精度损失问题，结果会被当作int处理，建议改成5.0
	cout << "该同学平均分为" << average << "分" << endl;
	

	system("pause");
	return 0;
}