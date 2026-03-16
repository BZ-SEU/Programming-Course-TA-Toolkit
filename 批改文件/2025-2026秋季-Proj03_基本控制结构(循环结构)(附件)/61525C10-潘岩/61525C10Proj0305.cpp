#include<iostream>
using namespace std;
int main()
{
	int n;
	cout << "Input n(n<50):";
	cin >> n;
	int sum = 0;		//？ 数据类型设计错
	int t = 1;
	for (int i = 1; i <= n; i++)
	{
		if (i != n) cout << i << "!+";
		else cout << n << "!=";
		t *= i;
		sum += t;
	}
	cout << sum << endl;
	return 0;
}