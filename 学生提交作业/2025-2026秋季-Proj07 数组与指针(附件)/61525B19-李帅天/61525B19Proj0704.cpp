#include<iostream>

using namespace std;
/**
*@brief 将卷积后的新特征存储在动态数组中，并将该数组首地址做为函数的返回值
*
*@param fs  原始特征信号在内存空间中存放的首地址
*@param flt 卷积核存放的首地址
*@param fm_w 原始特征信号长度
*@param fm_f 卷积核长度
*@param fm_s 卷积步长
*@return double* 卷积后的新特征数组首地址
*/
double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s) {
	int wl = static_cast<int>((fm_w - fm_f) / fm_s) + 1;
	double* result = new double[wl] {0};
	for (int i = 0; i < wl; ) {
		for (int j = 0; j < fm_w - fm_f + 1; j += fm_s, i++) {
			int temp = j;
			for (int n = 0; n < fm_f; n++, temp++) {
				result[i] += flt[n] * fs[temp];
			}
		}
	}
	return result;
}

int main() {
	double filter[] = { -2.5,0,1,1.5 };
	const int w = 20;
	double featuring[w]{ 0 };
	for (int i = 0; i < w; i++) {
		featuring[i] = 1 + rand() % 20;
	}
	int fm_s = 2;
	int fm_f = sizeof(filter) / sizeof(double);
	int wl = static_cast<int>((w - fm_f) / fm_s) + 1;
	double* newfeat = conv(featuring, filter, w, fm_f, fm_s);
	cout << "卷积核：" << endl;
	for (int i = 0; i < fm_f; i++)
		cout << filter[i] << '\t';
	cout << endl << "特征信号：" << endl;
	for (int i = 0; i < w; i++) {
		cout << featuring[i] << '\t';
		if ((i + 1) % 10 == 0)
			cout << endl;
	}
	cout << endl << "卷积后的特征值：" << endl;
	for (int i = 0; i < wl; i++) {
		cout << newfeat[i] << '\t';
	}
	return 0;
}