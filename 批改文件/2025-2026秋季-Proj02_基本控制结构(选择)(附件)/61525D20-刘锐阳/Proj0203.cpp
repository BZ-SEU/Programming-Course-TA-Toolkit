#include <iostream>
#include<string>
using namespace std;

string formatnumber(int num) {
	if (num < 0) {
		return"(" + to_string(num) + ")";
	}
	    return to_string(num);
}
int main() {
	float num1, num2;
	char op;
	cout << "输入操作数1，运算符，操作数2:" << endl;
	cin >> num1 >> op >> num2;
	int result;
	switch (op) {
	case'+':
		result = num1 + num2;
		break;
	case'-':
		result = num1 - num2;
		break;
	case'*':
		result = num1 * num2;
		break;
	case'/':
		if (num2 == 0) {
			cout << "除数不能为零!" << endl; //除数为零时就不要输出结果了
		}
		result = num1 / num2;
		break;
	default:
		cout << "运算符无效" << endl;
	}

	cout << formatnumber(num1) << op << formatnumber(num2) << "=" << result << endl;
	return 0;




	return 0;

}