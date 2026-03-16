#include <iostream>
#include <cmath> //引入数学库以使用fabs函数
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2, double& x1, double& x2) {
	double x10 = x1, x20 = x2;
	int t = 0;
	while(t<=100){
		x1 = (b1 - a12 * x2) / a11;
		x2 = (b2 - a21 * x1) / a22;
		if((fabs(x1-x10)<1e-6)&&(fabs(x2-x20)<1e-6))
			break;
		x10 = x1; x20 = x2;
		t++;
	}
}
int main() {
	double a11, a12, b1, a21, a22, b2, x1 = 1, x2 = 1;
	std::cout << "���뷽����ϵ��" << std::endl;
	std::cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;


	if (fabs(a11 * a22 - a21 * a12) < 1e-6) {
		std::cout << "������Ψһ��";
		return 0;
	}
	if (a11 == 0) {
		x2 = b1 / a12;
		x1 = (b2 - a22 * x2) / a21;
		return 0;
	}
	if (a22 == 0) {
		x1 = b2 / a21;
		x2 = (b1 - a11 * x1) / a12;
		return 0;
	}

	Jacobi(a11, a12, b1, a21, a22, b2, x1, x2);
	std::cout << "x1=" << x1 << "  " << "x2=" << x2;
}
/*ʹ�����ô��ݣ���x1,x2����������
��������ʽ�ų��޽�����������,���������ſɱ��㷨�з�ĸΪ�����*/
