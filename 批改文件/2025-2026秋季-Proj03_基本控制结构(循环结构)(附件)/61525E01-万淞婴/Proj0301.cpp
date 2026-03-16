#include<iostream>
#include<iomanip>
using namespace std;
static int f(int i) {
	if (i == 1 || i == 2) return 1;
	else return f(i - 2) + f(i - 1);
}
int main() {
	double sum = 0.0;
	double k;
	double q[18];		//? 无需定义数组
	for (int i = 0; i <= 17; i++) {
		k = static_cast<double>(f(i + 3)) / static_cast<double>(f(i + 2));
		sum += k;
	
		if (i % 6 == 0) {
			cout << endl;
		}
		cout <<left<<setw(12) <<sum;
	}

	//？ 删去多余空行
}
