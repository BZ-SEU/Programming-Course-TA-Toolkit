#include<iostream>
#include<fstream>
const int MAX = 1000;
using namespace std;
double distance2(int x1, int y1, int z1, int x2, int y2, int z2) {
	int sum = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) + (z1 - z2) * (z1 - z2);
	return sum;
}
int main() {
	ifstream fin("Jerry1.in");
	if (!fin.is_open()) {
		cout << "找不到输入文件Jerry1.in!" << endl;
		return 1;
	}
	int T;
	fin >> T;
	while (T--) {
		int n, h, r;
		fin >> n >> h >> r;
		int x[MAX], y[MAX], z[MAX];
		for (int i = 0; i < n; i++) {
			fin >> x[i] >> y[i] >> z[i];
			cout << x[i] << " " << y[i] << " " << z[i] << endl;
		}

	}
}
// 哥们我研究了半天你的输出在哪结果发现你没有输出任何结果
// 你这是一个读入数据的框架代码 你需要在读入数据后面加上你的逻辑处理和输出代码
// 何意味