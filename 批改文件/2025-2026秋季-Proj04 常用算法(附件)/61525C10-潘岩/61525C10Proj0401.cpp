#include<iostream>
#include<fstream>
#include<cmath>
using namespace std;
bool check(int n) //判断素数
{
	bool f = 1;
	for (int i = 2; i <= floor(sqrt(n)); i++)
	{
		if (n % i == 0)
		{
			f = 0;
			break;
		}
	}
	return f;
}
int main()
{
	ofstream ofile;
	ofile.open("res.txt");
	int ans = 0;//计数
	for (int i = 2; i <= 1000; i++)		//？ 可优化，除去2以外的偶数
	{
		int a = i, b = 0;
		int t = 0; //t记录位数
		while (a != 0)
		{
			t++;
			a /= 10;
		}
		t--;
		a = i;
		while (a != 0) //b即为逆序数
		{
			int k = a % 10;
			b += k * pow(10, t);		//? 注意消除“强制类型转换”
			t--;
			a /= 10;
		}

		if (check(i) && check(b)) {		//？ 若i不是素数，可不再处理逆数
			cout << i << endl;
			ans++;
			ofile << i << endl;
		}
	}
	cout << "一共有" << ans << "个" << endl;
	ofile << "一共有" << ans << "个" << endl;
	return 0;
}