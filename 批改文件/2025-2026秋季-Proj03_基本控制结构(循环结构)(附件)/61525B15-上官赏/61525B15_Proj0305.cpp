#include <iostream>

using namespace std;

int main() {
	unsigned long long sum{ 0 }, temp{ 1 };
	int n{ 0 };
	while (true){
		cout << "请输入n(n<62,非整数会向下取整)以计算阶乘和(建议n<20,超过会导致不精准！): ";
		if (cin >> n) {
			if (n <= 0) {
				cout << "非法输入,请重试" << endl;
				continue;
			}
			else if (n < 20) {
				break;
			}
			else if (n < 62) {
				cout << "过大输入！结果将不精准!" << endl;
				break;
			}
			else if (n >= 62) {
				cout << "极大输入！结果将溢出！请重新输入!" << endl;
				continue;
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		temp *= i;
		sum += temp;
		if (i == n) {
			cout << i << "!";
		}
		else {
			cout << i << "! + ";
		}
	}
	cout << " = " << sum;
	return 0;
}