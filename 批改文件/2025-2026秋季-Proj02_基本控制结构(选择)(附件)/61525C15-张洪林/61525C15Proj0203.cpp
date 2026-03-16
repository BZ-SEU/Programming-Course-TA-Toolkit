#include<iostream>
using namespace std;
int main(){
	int num1, num2;
	char op;
	cout << "输入运算数字以及运算符";
	cin >> num1 >> op >> num2;
	int result;
	//cout << "得数" << result;
	switch (op) {
		case'+':
			result = num1 + num2;break;
		case'-':
			result = num1 - num2;break;
		case'*':
			result = num1 * num2;;break;
		case'/':
			if (num2 == 0) { cout << "除数不为0" << false << endl;return 1; }
			else { result = num1 / num2; }break;
	}
	cout << "得数" << result;
	return 0;
}