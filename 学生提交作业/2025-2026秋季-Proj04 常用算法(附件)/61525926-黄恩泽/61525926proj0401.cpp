#include <iostream>
#include <cmath>
#include <iomanip>
#include <fstream>
using namespace std;

int main() {
	int m[1000], n, i, a, b, c, d, t, j, s, u, p, y[1000], num = 0;
	//定义数组
	for (t = 0; t < 1000; t++) {
		m[t] = t + 1;
		y[t] = 1;            //定义判断数组
	}
	for (i = 0; i < 1000; i++) {
		u = m[i];
		for (j = 1; j <= sqrt(i); j++) {
			s = m[i] % m[j];
			if (s == 0) {
				y[i] = 0;            //非素数对应的判断数组数为0
			}
		}
		if (m[i] != 0) {
			d = m[i] % 10;
			if (m[i] >= 10) {
				c = (m[i] / 10) % 10;
				if (m[i] >= 100) {
					b = (m[i] / 100) % 10;
					a = m[i] / 1000;
				}
			}
			//计算位数
			int count = 0;
			u = m[i];
			while (u >= 1) {
				count++;
				u = u / 10;
			}
			//计算反序数
			switch (count) {
			case 1:n = d;
				break;
			case 2:n = d * 10 + c;
				break;
			case 3:n = d * 100 + c * 10 + b;
				break;
			case 4:n = 1000 * d + c * 100 + b * 10 + a;
				break;
			}
			for (p = 2; p <= sqrt(n); p++) {
				if (n % p == 0)
					y[i] = 0;              //非素数对应的判断数组数为0
			}
		}
	}
	//计数
	for (i = 0; i < 1000; i++) {
		if (y[i] != 0) {
			num++;
		}
	}
	cout << "1000以内的可逆素数有：" << num << "个" << endl;
	for (i = 0; i < 1000; i++) {
		if (y[i] != 0) {
			cout << m[i] << endl;
		}
	}
	//写入文件
	ofstream ofile;
	ofile.open("res.txt");
	if (!ofile) {
		cout << "file open error\n";
		return 1;
	}
	ofile << "1000以内的可逆素数有：" << num << "个" << endl;
	for (i = 0; i < 1000; i++) {
		if (y[i] != 0)
			ofile << m[i] << endl;
	}
	ofile.close();

	return 0;
}