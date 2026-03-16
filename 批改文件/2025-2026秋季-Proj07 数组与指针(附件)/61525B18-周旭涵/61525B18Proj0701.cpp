#include<iostream>
using namespace std;
void Ctrllamp(int p[], int n, int k)
{
	for (int i = 0; i < n; i++)
	{
		p[i] = 0;
	}
	for (int j = 2; j <= k; j++)
	{
		for (int x = 0; x < n; x++)
		{
			if ((x + 1) % j == 0)
			{
				if (p[x] == 0)
					p[x] = 1;
				else
					p[x] = 0;
			}
		}
	}
}
int main()
{
	int n,k;
	cout << "请按序输入有多少灯，多少人" << endl;
	cin >> n >> k;
	int* p = new int[n]{};
	Ctrllamp(p, n, k);
	for (int i = 0; i < n; i++)
	{
		if (p[i] == 1)
		{
			cout << i+1 <<'\t';
		}
	}
	delete []p;
	system("pause");
	return 0;
}