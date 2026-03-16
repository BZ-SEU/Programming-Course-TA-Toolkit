#include <iostream>
#include <iomanip>
using namespace std;

// 此代码的作用：通过递归法实现求反弹高度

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
	if (i == 0) return h;
	return high(h, r, i - 1) * r;
}

/*
a)对于递推法，是使用循环在一次函数调用中直接输出结果
  对于递归法，是使用函数的嵌套调用实现结果的输出
b)从代码简洁性来看，递归的所写的函数更为简洁；从代码的易读性来看，递推的代码本身更容易接受
*/