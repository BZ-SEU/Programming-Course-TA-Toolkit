#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;
//fw特征值
//ff卷积核
//fs步长

double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s) {
	int wl = (fm_w - fm_f) / fm_s + 1;
	double* result = new double[wl];
	for (int i = 0; i < wl; i++) {
		double sum = 0.0;
		for (int j = 0; j < fm_f; j++) {
			sum += flt[j] * fs[i*fm_s + j];
		}
		result[i] = sum;
	}
	return result;
}
int main() {
	int seed;
	cout << "Enter a seed" << endl;
	cin >> seed;
	srand(seed);
	int fm_f = 4;
	int fm_w = 20;
	double* features = new double[fm_w];
	double* filter = new double[fm_f] {-2.5, 0, 1, 1.5};
	int fm_s = 2;
	cout << "卷积核:" << endl;
	for (int i = 0; i < fm_f; i++) {
		cout << filter[i] << "\t";
	}
	cout << endl << "特征信号：" << endl;
	
	for (int i = 0; i < fm_w; i++) {
		features[i] = rand() % 21;			//？ 算法错
		cout << features[i] << "\t";
		if ((i + 1) % 10 == 0) {
			cout << endl;
		}
	}
	cout << endl << "卷积后的特征值：" << endl;
	double* result = conv(features, filter, fm_w, fm_f, fm_s);
	for (int i = 0; i < (fm_w - fm_f) / fm_s + 1; i++) {
		cout << result[i] << "\t";
	}
	double fs[] = { 1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0 };
	cout << endl << endl<< "特征信号:" << endl;
	for (int i = 0; i < 27; i++) {		//？ 如何提高代码的性能，避免“27”字面常量
		cout << fs[i] << "\t";
		if ((i + 1) % 10 == 0) {
			cout << endl;
		}
	}
	cout << endl;
	double flt1[] = { -1,1 };
	int w = 26, f = 2, s = 1;
	double* result1 = conv(fs, flt1, w, f, s);
	for (int i = 0; i < (w - f) / s ; i++) {
		if (result1[i] > 8 && result1[i + 1] > 0) {
			cout << "在" << i << "位置，检测到【上升】信号" << endl;
		}
		if (fabs(result1[i]) > 8 && fabs(result1[i + 1]) > 8) {
			cout << "在" << i << "位置，检测到【毛刺】信号" << endl;
		}
	}
	delete[] result;
	delete[] features;
	delete[] filter;
	delete[] result1;
	return 0;
}