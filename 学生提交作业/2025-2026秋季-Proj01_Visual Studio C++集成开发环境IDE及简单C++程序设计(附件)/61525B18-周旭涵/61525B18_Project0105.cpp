#include<iostream>
using namespace std;
int main()
{
	int scorearr[5];
	int m = 0;
	for (int i = 0; i < 5; i++)
	{
		cout << "请输入第" << i+1 << "门成绩" << endl;
		cin >> scorearr[i];
		m = m + scorearr[i];
	}
	double average = m / 5;
	cout << "该同学平均分为" << average << "分" << endl;
	

	system("pause");
	return 0;
}