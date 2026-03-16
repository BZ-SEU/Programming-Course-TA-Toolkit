#include <iostream>
using namespace std;

void Ctrllamp(int n, int k, int light[])
{
	if (n > 1)
	{
		for (int i = 2; i <= k; i++)
		{
			for (int j = 0; j < n; j++)
			{
				if ((j+1) % i == 0)
				{
					light[j] = 1 - light[j];
				}
			}
		}
	}
}
int main()
{
	int n = 0, k = 0;
	cout << "请输入灯总数和人数：";
	cin >> n >> k;
	int* light = new int[n] {};
	Ctrllamp(n, k, light);
	for (int i = 0; i < n; i++)
	{
		if (light[i] != 0)
		{
			cout << i+1<<" ";
		}
	}
	delete[] light;
}