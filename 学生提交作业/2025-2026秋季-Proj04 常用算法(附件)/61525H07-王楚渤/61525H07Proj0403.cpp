#include<iostream>;
#include<cmath>;
#include<fstream>;
using namespace std;
int main() {
	ofstream ofile("my_out_file.txt");
	int p = 2, q, r;
	int count = 0;
	double s;
	for (p;p <= 4;p++) {
		for (q = p;q <= 3 * p / (p - 1);q++) {
			if ((p * q - p - q) > 0) {//检查成立条件，防止出现除数等于0，或除出来小数的情况
				for (r = q;r <= 2 * p * q / (p * q - p - q);r++) {
					if (p * q * r - p * q - q * r - p * r > 0) {
						s = p * q * r / (p * q * r - p * q - q * r - p * r);//不单独设置s的循环，节省时间
						if (s < r || (int)s != s) continue;
						if ((int)s == s) {//确认s是整数
							ofile << "solution:(" << p << ',' << q << ',' << r << ',' << s << ')' << endl;
							count++;
						}
					}
				}
			}
		}
	}
	ofile << "***" << "integer solution=" << count;
	ofile.close();
}
