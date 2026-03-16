#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	int n;
	double 	fib0 = 1.0, fib1 = 2.0, fib2,total=2 ;//定义数列参数
	cout << setw(15) << fib1 / fib0 << setw(15);
	for (n = 2; n <= 18; n++) {
		fib2 = fib0 + fib1;
		total = total + fib2 / fib1;//计算总和，不用每次重新加
		cout <<setw(15)<< total;
		if (n % 6 == 0) cout << endl;
		fib0 = fib1; fib1 = fib2;
		
	}
	return 0;

	
	

}