#include<iostream>
#include<cstdlib>
#include<ctime>
#include<iomanip>
using namespace std;

double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s) {
	int wl = (fm_w - fm_f) / fm_s + 1;
	double* result = new double[wl];
	for (int i = 0; i < wl; i++) {
		double sum = 0;
		int head = i * fm_s;
		for (int j = 0; j < fm_f; j++) {
			sum += flt[j] * fs[j+head];
		}
		result[i] = sum;
	}
	return result;
}


int main() {
	srand(time(0));
	double filter[] = { -2.5,0,1,1.5 };
	int w = 20;
	double fs[20];
	for (int i = 0; i < 20; i++) {
		fs[i] = rand() % 20 + 1;
	}
	double* result = conv(fs, filter, w, 4, 2);
	cout << "卷积核：" << endl;
	for (int i = 0; i < 4; i++) {
		cout << setw(6) << filter[i];
	}
	cout << endl << "特征信号："<<endl;
	for (int i = 0; i < 10; i++) {
		cout << setw(6) << fs[i];
	}
	cout << endl;
	for (int i = 10; i < 20; i++) {
		cout << setw(6) << fs[i];
	}
	cout << endl << endl << "卷积后的特征值:" << endl;
	for (int i = 0; i < 9; i++) {
		cout << setw(6) << result[i];
	}

	cout << endl<< "--------------------------------------------------------------" << endl << "接下来是第四问" << endl;
	double fs2[] = { 1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0 };
	for (int i = 0; i < 27; ++i) {
		cout << setw(6) << fs2[i];
		if ((i+1) % 10 == 0) cout << endl;
	}
	cout << endl;
	double filter2[]{ -1,-1,1 };
	double* result2 = conv(fs2, filter2, 27, 3, 1);
	for (int i = 0; i < 25; i++) {
		if (result2[i] > 7) cout << "在 " << i + 1<<" 位置，检测到[上升]信号"<<endl;
	}
	double filter3[]{ 1,-1,1 };
	double* result3 = conv(fs2, filter3, 27, 3, 1);
	for (int i = 0; i < 25; i++) {
		if (result3[i] > 18) cout << "在 " << i + 1 << " 位置，检测到[毛刺]信号" << endl;
	}
}