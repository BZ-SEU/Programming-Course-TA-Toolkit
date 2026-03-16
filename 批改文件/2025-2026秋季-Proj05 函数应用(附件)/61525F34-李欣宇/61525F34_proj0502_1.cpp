#include <iostream>
#include <iomanip>
using namespace std;

// 此代码的作用：通过递推法实现求反弹高度

double high(double h, double r, int i);

int main()
{
	double h, r;
	int i;
	cout << "请输入小球的初始高度，反弹率和反弹次数：" << endl;
	cin >> h >> r >> i;

	if (h < 0 || r <= 0 || r >= 1 || i < 0)
	{
		cout << "您输入的数据非法";
		return 1;
	}

	// 输出表头
	cout << setw(10) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << endl;

	double total_distance = 0; // 总路程
	double current_height = h; // 当前高度

	for (int count = 1; count <= i; count++)
	{
		// 下落路程
		total_distance += current_height;

		// 反弹高度
		double jump = high(h, r, count);

		// 上升路程
		if (count > 1) total_distance += current_height;

		// 输出当前次数的数据
		cout << setw(10) << count << setw(10) << total_distance << setw(10) << jump << endl;

		// 更新当前高度
		current_height = jump;
	}
}

double high(double h, double r, int i)
{
	double height = h; // 初始高度
	for (int count = 1; count <= i; count++)
	{
		height *= r; 
	}
	return height; // 返回迭代i次后的高度
}