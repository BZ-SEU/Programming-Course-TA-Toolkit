#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	int i = 0;
	for (double p = 2.0; p <= 4.0; p++) {
		for (double q = p; q <= 6.0; q++) {		//? 上限可代码计算获得
			for (double r = q; r <= 42.0; r++) {	//? 上限可代码计算获得
				for (double s = r; s <= 42.0; s++) {	//? s无需枚举
					if ((fabs(double(1.0 / p) + double(1.0 / q) + double(1.0 / r) + double(1.0 / s)-1.0)<1e-9) && p <= q && q <= r && r <= s) {
						cout << "solution : (" <<setw(2)<< p << " , " <<setw(2)<< q << " , " <<setw(2)<< r << " , " <<setw(2)<< s << ")" << '\n';
						i++;
					}
				}
			}
		}
	}
	cout << i << " integer solutions";
}
//通过初步计算，限定p，q，r，s的取值范围，以保证结果的正确性及求解效率