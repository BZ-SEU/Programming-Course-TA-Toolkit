//输出18个数列和
#include <iostream>
#include <iomanip>

using namespace std;

int main() {
	const int N = 18;//将N提出来,方便拓展 //非常好
	double x0{1}, x1{2}, x2, x3;//x0 x2表示分母,x1 x3表分子,其中x2x3是中间量
	double result{0};
	for (int i = 1; i <= N; i++) {
		result += x1 / x0;
		if (i % 6) {//i不是6的倍数
			cout << setw(8) << result;
		}
		else {
			cout << setw(8) << result << endl;
		}
		x2 = x1;//把下一次分母中间量定好
		x3 = x1 + x0;//下一次分子中间量
		x1 = x3;
		x0 = x2;
	}
	return 0;
}