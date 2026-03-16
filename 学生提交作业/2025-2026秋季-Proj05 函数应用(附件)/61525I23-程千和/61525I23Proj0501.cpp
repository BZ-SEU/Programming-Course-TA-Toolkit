#include <iostream>
using namespace std;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	double x1 = 1, x2 = 1;
	double _x1 = 0, _x2 = 0;
	//robustness: Illegal input case:
	if (a11 == 0 && a12 == 0 ) {
		cout << "illegal input" << endl;
		return;
	}
	if (a21 == 0 && a22 == 0 ) {
		cout << "illegal input" << endl;
		return;
	}
	if (a11 == 0 && a21 == 0) {
		cout << "illegal input" << endl;
		return;
	}
	if (a21 == 0 && a22 == 0) {
		cout << "illegal input" << endl;
		return;
	}
	// robustness:Direct solution case:
	if (a11 == 0) {
		x2 = b1 / a12;
		x1 = (b2 - a22 * x2) / a21;
		cout << "x1= " << x1 << "\tx2= " << x2 << endl;
		return;
		
	}
	if (a12 == 0) {
		x1 = b1 / a11;
		x2 = (b2 - a21 * x1) / a22;
		cout << "x1= " << x1 << "\tx2= " << x2 << endl;
		return;
	}
	if (a21 == 0) {
		x2 = b2 / a22;
		x1 = (b1 - a12 * x2) / a11;
		cout << "x1= " << x1 << "\tx2= " << x2 << endl;
		return;
	}
	if (a22 == 0) {
		x1 = b2 / a21;
		x2 = (b1 - a11 * x1) / a12;
		cout << "x1= " << x1 << "\tx2= " << x2 << endl;
		return;
	}
	return;
	
	
	
	while (abs(_x1 - x1) > 1e-6 || abs(_x2 - x2) > 1e-6) {
		x1 = _x1;
		x2 = _x2;
		_x1 = (1 / a11) * (b1 - a11 * x1 - a12 * x2 + a11 * x1);
		_x2 = (1 / a22) * (b2 - a21 * x1 - a22 * x2 + a22 * x2);

	}
	cout << "x1= " << _x1 << "\tx2= " << _x2 << endl;
}

int main() {
	double a11, a12, b1, a21, a22, b2;
	cout << "Enter coefficients a11, a12, b1 for the first equation (a11*x1 + a12*x2 = b1): ";
	cin >> a11 >> a12 >> b1;
	cout << "Enter coefficients a21, a22, b2 for the second equation (a21*x1 + a22*x2 = b2): ";
	cin >> a21 >> a22 >> b2;
	Jacobi(a11, a12, b1, a21, a22, b2);
	return 0;
}

//Return Result x1,x2

void Improved_Jacobi(double a11, double a12, double b1, double a21, double a22, double b2,double & ResultX1, double& ResultX2) {
	double x1 = 1, x2 = 1;
	double _x1 = 0, _x2 = 0;
	//robustness: Illegal input case:
	if (a11 == 0 && a12 == 0) {
		cout << "illegal input" << endl;
		return;
	}
	if (a21 == 0 && a22 == 0) {
		cout << "illegal input" << endl;
		return;
	}
	if (a11 == 0 && a21 == 0) {
		cout << "illegal input" << endl;
		return;
	}
	if (a21 == 0 && a22 == 0) {
		cout << "illegal input" << endl;
		return;
	}
	// robustness:Direct solution case:
	if (a11 == 0) {
		x2 = b1 / a12;
		x1 = (b2 - a22 * x2) / a21;
		ResultX1 = x1;
		ResultX2 = x2;
		return;

	}
	if (a12 == 0) {
		x1 = b1 / a11;
		x2 = (b2 - a21 * x1) / a22;
		ResultX1 = x1;
		ResultX2 = x2;
		return;
	}
	if (a21 == 0) {
		x2 = b2 / a22;
		x1 = (b1 - a12 * x2) / a11;
		ResultX1 = x1;
		ResultX2 = x2;
		return;
	}
	if (a22 == 0) {
		x1 = b2 / a21;
		x2 = (b1 - a11 * x1) / a12;
		ResultX1 = x1;
		ResultX2 = x2;
		return;
	}




	while (abs(_x1 - x1) > 1e-6 || abs(_x2 - x2) > 1e-6) {
		x1 = _x1;
		x2 = _x2;
		_x1 = (1 / a11) * (b1 - a11 * x1 - a12 * x2 + a11 * x1);
		_x2 = (1 / a22) * (b2 - a21 * x1 - a22 * x2 + a22 * x2);

	}
	ResultX1 = _x1;
	ResultX2 = _x2;
	return;
}

int Improved_main() {//Return Result x1,x2
	double a11, a12, b1, a21, a22, b2;
	cout << "Enter coefficients a11, a12, b1 for the first equation (a11*x1 + a12*x2 = b1): ";
	cin >> a11 >> a12 >> b1;
	cout << "Enter coefficients a21, a22, b2 for the second equation (a21*x1 + a22*x2 = b2): ";
	cin >> a21 >> a22 >> b2;
	double ResultX1=0, ResultX2=0;
	Improved_Jacobi(a11, a12, b1, a21, a22, b2,ResultX1, ResultX2);
	cout << "x1= " << ResultX1 << "\tx2= " << ResultX2 << endl;
	return 0;
}