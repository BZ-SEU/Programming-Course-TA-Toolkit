#include<iostream>
using namespace std;
int main()
{
	int n;
	cout << "请输入一组非正整数数，以1结尾:";
	cin >> n;
	if (n > 1) {			//?  控制逻辑不合题意
		cout << "非法输入！" << endl;
		return 0;
	}
	int ans = 0, minn1, minn2; //1为最小 2为次小
	minn1 = n;
	minn2 = 1;
	while (n < 1)
	{
		ans += 1;
		if (n <= minn1) minn1 = n;
		else minn2 = min(minn2, n);
		cin >> n;
	}
	if (n > 1) {
		cout << "非法输入！" << endl;
		return 0;
	}
	cout << "总数为：" << ans << endl;
	cout << "最小数为：" << minn1 << endl;
	cout << "次小数为：" << minn2 << endl;
	return 0;
}