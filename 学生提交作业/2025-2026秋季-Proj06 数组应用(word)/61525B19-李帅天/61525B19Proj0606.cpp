//胜利逃亡(钻奶酪)
#include<iostream>
#include<cmath>
#include<fstream>

using namespace std;

double dist(int x, int y, int z, int a, int b, int c) {             //函数计算两点距离
	return sqrt((x - a) * (x - a) + (y - b) * (y - b) + (z - c) * (z - c));
}
int main() {
	ifstream ifile("jerry.txt");                //文本输入数据
	if (!ifile) {
		cout << "Open file error!";
		return 1;
	}
	int T{ 0 };
	int n{ 0 }, h{ 0 }, r{ 0 };
	ifile >> T;
	int x, y, z, a, b, c;
	bool valid = true;
	for (int s = 0; s < T - 1; s++) {           //按照数据组数T进行循环
		ifile >> n >> h >> r;
		if (n < 1 || n>1000 || h < 1 || h>1e4) {  //对输入正确性进行判断
			cout << "数量/高度/半径数据超出约定的范围" << endl;
			return 1;
		}
		ifile >> x >> y >> z;               //输入第一个坐标
		for (int i = 0; i < n - 1; i++) {   //按照每组内空洞个数进行循环
			ifile >> a >> b >> c;           //输入第二个坐标
			if (abs(x) > 1e4 || abs(y) > 1e4 || abs(z) > 1e4 || abs(a) > 1e4 || abs(b) > 1e4 || abs(c) > 1e4) {  //对输入正确性进行判断
				cout << "坐标数据超出约定的范围" << endl;
				return 1;
			}
			if (dist(x, y, z, a, b, c) > 2 * r) {   //根据两点距离是否小于2*r判断能否钻奶酪；若两个相邻的洞之间不能钻，直接判断为No
				cout << "No" << endl;
				valid = false;
				break;
			}
			x = a, y = b, z = c;                    //将第二个坐标赋值给第一个坐标，然后输入第三个坐标，再进行新一轮计算，计算第二、三个坐标间的距离
		}
		if (valid || c + r >= h) {                  //能从下表面到上表面的情况
			cout << "Yes" << endl;
		}
	}
}