//用递归法求反弹高度
#include<iostream>
using namespace std;

//求反弹高度
double high(double h, double r, int i) {
	double fanh = h;
	if (i == 1) {
		fanh = h * r;
	}
	else {
		fanh = r * high(h, r, i - 1);
	}
	return fanh;
}

//求总路程
double total_high(double h, double r, int i) {
	if (i == 1) {
		return h;
	}
	else {
		double allh = total_high(h, r, i - 1) + 2 * high(h, r, i-1);
		return allh;
	}
}

//输入数据并输出结果
int main() {
	double h, r;
	int i,j=1;
	cout << "请依次输入小球初始高度、反弹率、反弹次数：" << endl;
	cin >> h >> r >> i;
	cout << "次数" << '\t' << "总路程" << '\t' << "反弹高度" << endl;
	for (j = 1; j <= i; j++) {
		cout << j << '\t' << total_high(h, r, j) << '\t' << high(h, r, j)<<endl;
	}
	return 0;
}

//a.递推算法从初始条件开始，通过循环推导出后续结果。递归法设置i=1时的返回值
// i>1时通过不断求i-1时的值来与i=1的返回值产生联系，从而求出相应数据。
//b.我认为递推法更好。递推法不需要多次调用函数，效率高。同时递推法代码可读性更高。