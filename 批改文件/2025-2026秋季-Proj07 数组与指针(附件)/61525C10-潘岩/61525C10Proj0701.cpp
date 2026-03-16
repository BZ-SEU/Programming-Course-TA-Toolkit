#include<iostream>
using namespace std;
void Ctrllamp(bool* &open, int k, int n)		//? 参数类型：bool* open即可，无需引用
{
	for (int i = 0; i < n; i++)
	{
		if ((i + 1) % k == 0) open[i] = !open[i];
	}
}
int main()
{
	int n, k;
	cout << "请输入灯数和人数：";
	cin >> n >> k;
	bool* open = new bool[n] {};
	for (int i = 0; i < n; i++) open[i] = 1;
	for (int i = 1; i <= k; i++)
	{
		Ctrllamp(open, i, n);
	}
	for (int j = 0; j < n; j++) if (open[j]) cout << j + 1 << " ";
	cout << endl;
	delete[] open;
	return 0;
}