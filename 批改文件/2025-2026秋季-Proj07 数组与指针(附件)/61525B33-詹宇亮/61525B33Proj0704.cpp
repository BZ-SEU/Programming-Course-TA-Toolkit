#include<iostream>
#include<cstdlib>
#include<ctime>
#include<iomanip>
using namespace std;

//定义卷积函数
double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s) {
	//计算新特征信号长度
	int wl = (fm_w - fm_f) / fm_s + 1;

	//定义存储新特征信号的数组
	double* result = new double[wl];

	//进行卷积操作
	for (int i = 0; i < wl; i++) {
		double sum = 0.0;
		for (int j = 0; j < fm_f; j++) {
			sum += fs[i * fm_s + j] * flt[j];
		}
		result[i] = sum;
	}
	return result;
}

//主函数
int main() {
	double filter[] = { -2.5, 0, 1, 1.5 };
	const int fm_f = 4;
	const int fm_w = 20;
	int fm_s = 2;

	double featuresig[fm_w];
	srand(time(0));
	for (int i = 0; i < fm_w; i++) {
		featuresig[i] = rand() % 20 + 1;
	}

	double* result = conv(featuresig, filter, fm_w, fm_f, fm_s);

	cout << "卷积核: " << endl;
	for (int i = 0; i < fm_f; i++) {
		cout << left << setw(8) << filter[i];
	}
	cout << endl;

	cout << "特征信号: " << endl;
	for (int i = 0; i < fm_w; i++) {
		cout << left << setw(8) << featuresig[i];
		if ((i + 1) % 10 == 0) {
			cout << endl;
		}
	}

	cout << "卷积后的特征值: " << endl;
	int wl = (fm_w - fm_f) / fm_s + 1;
	for (int i = 0; i < wl; i++) {
		cout << left << setw(6) << result[i] << "  ";
		if ((i + 1) % 10 == 0) {
			cout << endl;
		}
	}

	delete[] result;

	return 0;
}