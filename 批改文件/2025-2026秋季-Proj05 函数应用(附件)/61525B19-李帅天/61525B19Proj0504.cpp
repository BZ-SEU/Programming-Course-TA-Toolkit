#include<iostream>
#include<iomanip>
using namespace std;
void primefactor(int n, int j) {
	if (n > 1 && n % j == 0) {
		cout << setw(5) << j;
		primefactor(n / j, j);
	}
	if (n > 1 && n % j != 0) {
		primefactor(n, j + 1);
	}
}
int main() {
	int arr[] = { 1,29,78,224,323 }, j = 2;
	for (int i = 0; i < 5; i++) {
		if (arr[i] == 1)
			cout << "  1:" << '\n';
		else {
			cout << setw(3) << arr[i] << ":";
			primefactor(arr[i], j);
			cout << '\n';
		}
	}
}
/*a)无需加入质数的判断，因为将n用从小到大的数整除，
较小的质数（例如2）可以多次作为质因子，以此保证后续
因子均为质数。也可以理解为，因子中的非质数被拆分为
了多个质数（例如8=2*2*2）
b）可以引入一个计数变量，计录质因子的个数，然后按照（个数-1），
在每个j后输出“*”         */