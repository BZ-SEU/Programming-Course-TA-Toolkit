#include<iostream>
#include<string>
using namespace std;
int main()
{
	char flag;
	int l=0, r=0,ans;
	cin >> l;
	cin >> flag;
	cin >> r;
	if (flag == '/' && r == 0)
	{
		cout << "除数不能为0!";
		return 0;
	}
	if (flag == '+') ans = l + r;
	if (flag == '-') ans = l - r;
	if (flag == '*') ans = l * r;
	if (flag == '/') ans = l / r;
	if (l < 0) cout << '(' << l << ')';
	else cout << l;
	cout << flag;
	if (r < 0) cout << '(' << r << ')';
	else cout << r;
	cout << '=';
	if (ans < 0) cout << '(' << ans << ')';
	else cout << ans;
	return 0;
}