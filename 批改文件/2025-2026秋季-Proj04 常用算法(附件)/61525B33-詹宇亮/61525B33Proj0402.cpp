#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

//定义一元三次函数
double f(double a, double b, double c, double d, double x) {
	return a * x * x * x + b * x * x + c * x + d;
}

//定义函数:二分法求解区间内的根
double midSection(double a, double b, double c, double d, double left, double right) {
	double mid;
	while (true) {
		mid = (left + right) / 2;
		double g = f(a, b, c, d, mid);
		if (fabs(g) < 1e-6) break;			
		if (f(a, b, c, d, left) * g < 0)
			right = mid;
		else
			left = mid;
	}
	return mid;			//?  可以考虑：如果[left,right]无根呢？
}

//定义函数进行排序（针对最多3个元素的数组）
void Rank(double arr[], int count) {
	//若只有1个元素，无需排序
	if (count <= 1) return;

	//若有2个元素，比较交换
	if (count == 2) {
		if (arr[0] > arr[1]) {
			double temp = arr[0];
			arr[0] = arr[1];
			arr[1] = temp;
		}
		return;
	}

	// 若有3个元素，通过三次比较交换完成排序(冒泡排序)
	if (count == 3) {
		if (arr[0] > arr[1]) {
			double temp = arr[0];
			arr[0] = arr[1];
			arr[1] = temp;
		}
		if (arr[1] > arr[2]) {
			double temp = arr[1];
			arr[1] = arr[2];
			arr[2] = temp;
		}
		if (arr[0] > arr[1]) {
			double temp = arr[0];
			arr[0] = arr[1];
			arr[1] = temp;
		}
	}
}

int main() {
	double a, b, c, d;
	cout << "请输入一元三次方程参数a,b,c,d: ";
	cin >> a >> b >> c >> d;

	double roots[3];  //用数组存储根（最多3个）
	int count = 0;    //记录根的数量

	//遍历区间寻根
	for (double x = -10.0; x <= 10.0; x += 1.0) {
		if (fabs(f(a, b, c, d, x)) < 1e-6) {
			//特殊情况:端点是根
			roots[count++] = x;
		}
		else {
			double next_x = x + 1.0;
			if (next_x > 10.0)
				break;
			double f_x = f(a, b, c, d, x);
			double f_next = f(a, b, c, d, next_x);
			if (f_x * f_next < 0) {
				//特殊情况:区间内有根
				double root = midSection(a, b, c, d, x, next_x);
				roots[count++] = root;
			}
		}
	}

	//输出前的准备工作
	//Rank(roots, count);		//?  算法自左搜索，已是从小到大，无效再排序
	cout << fixed << setprecision(6);

	//循环输出
	for (int i = 0; i < count; ++i) {
		cout << "此方程的根为：" << roots[i] << endl;
	}

	return 0;
}