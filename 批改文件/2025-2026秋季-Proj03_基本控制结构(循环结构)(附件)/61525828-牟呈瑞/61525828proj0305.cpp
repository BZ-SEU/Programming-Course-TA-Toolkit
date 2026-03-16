#include<iostream>
using namespace std;
int main()
{
	int n;
	cout << "input n(0<n<50)";
	cin >> n;
	if (n >= 50 || n <= 0)
		cout << "nÊäÈë´íÎó";
	int sum = 0;
	int t = 1;
	cout << "sum=";
	for (int i = 1;i <= n;i++)
	{
		t = t * i;
		if (i != n)
			cout << i << "!+";
		else
			cout << i << "!";
		sum = sum + t;
	}
	cout << "=" << sum << endl;
	return 0;
}