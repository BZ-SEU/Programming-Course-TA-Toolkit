#include <iostream>
using namespace std;

int main()
{
	int a, b, c, d, e,f;
	cout << "请输入五门功课成绩a,b,c,d,e:";
	cin >> a >> b >> c >> d >> e;
	f = a + b + c + d + e;
	double h;
	h = f / 5.0;
	cout << "平均分为：" << h << endl;
	return 0;
}
