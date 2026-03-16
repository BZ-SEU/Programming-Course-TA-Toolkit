#include <iostream>
using namespace std;

// 代码功能：
/*
		有 n 盏灯，编号为 1~n，第 1 个人把所有灯关闭，第 2 个人按下所有编号为 2 的倍
		数的开关（这些灯将被打开），第 3 个人按下所有编号为 3 的倍数的开关（其中关掉的
		灯将被打开，开着的灯将被关闭），依此类推。一共有 k 个人，问最后有哪些灯开着？
*/

void Ctrllamp(bool* &n, int k);			//！ void Ctrllamp(bool* n, int k);  也可以，n可不为引用类型

int n, k;

int main()
{
	// 说明：代码中通过动态数组存储 n 盏灯的开关状态，其中 false 代表关，true 代表开

	cout << "输入灯的盏数 n 和人数 k：" << endl;
	cin >> n >> k;

	bool* p = new bool[n] {true, true, true, true, true};	//? 若n不为5呢？如：n=3, 10

	Ctrllamp(p, k);

	for (int i = 0; i < n; i++)
	{
		if (p[i]) cout << i + 1 << ' ';
	}

	delete[] p;
}

void Ctrllamp(bool*& p, int k)
{
	for (int interval = 1; interval <= k; interval++)
	{
		for (int j = 0; j < n; j++)
		{
			if ((j + 1) % interval == 0) p[j] = !p[j];
		}
	}
}