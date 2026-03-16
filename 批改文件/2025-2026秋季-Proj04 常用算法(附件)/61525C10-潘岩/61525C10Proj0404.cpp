#include<iostream>
#include<fstream>
#include<cmath>
using namespace std;

int main()
{
	int n,a,k;
	int ans[100000], p = 0; //p为计数器
	ifstream ifile;
	ofstream ofile;
	ifile.open("data.txt");
	ofile.open("password.txt");
	ifile >> n >> a >> k;
	if (!ifile)
	{
		cout << "file open error!" << endl;
		return 1;
	}
	int maxn = 0;
	for (int i = 0; i < n; i++)
	{
		maxn += 9 * pow(10, i);
	}
	for (int i = 0; i <= maxn; i++)
	{
		int f = i, e = a;
		int t = 0, s = 0; //t用来计数,s用来一票否决
		while (f != 0||e != 0)
		{
			int q = f % 10, r = e % 10;
			f /= 10;
			e /= 10;
			int m = abs(q - r);
			if (m != 0 && m != 1 && m != 9)
			{
				s = 1;
				break;
			}
			if (m == 1 || m == 9) t++;
		}
		if (s == 1) continue;
		if (t <= k) ans[p++] = i;		//？ 最好有一个约束，避免ans数组访问越界
	}
	for (int i = 0; i < p; i++)
	{
		cout << ans[i] << endl;
		ofile << ans[i] << endl;
	}
	ifile.close();
	ofile.close();
	return 0;
}