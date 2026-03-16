//简单计算器！
#include <iostream>
#include <string>

//using namespace std;
//上CSDN学了点骚操作
std::string KuoHao(int num) {
	if (num < 0) {
		return "(" + std::to_string(num) + ")";
	}
	return std::to_string(num);
}//我想这是定义了一个KuoHao函数,将负数转化为带括号的字符串,正数输出字符串类型

int main() {
	using std::cout;
	using std::cin;
	using std::endl;
	int num1, num2, result{};
	char FuHao;//定义符号FuHao,接收运算符
	cout << "请输入运算表达式(仅支持整数运算,例如 a + b ): " << endl;
	cin >> num1 >> FuHao >> num2;
	if (num2 == 0 && FuHao == '/') {//先排除除数为零
		cout << "除数不能为零！你想干啥？" << endl;
		return 0;
	}
	switch (FuHao) {//开始判断
	case('+'):
		result = num1 + num2;
		break;
	case('-'):
		result = num1 - num2;
		break;
	case('*'):
		result = num1 * num2;
		break;
	case('/'):
		result = num1 / num2;
		break;
	default:
		cout << "未知运算符！你是否正确使用空格输入格式？" << endl;
	}
	//下面开始数字格式化
	std::string kuohao_num1 = KuoHao(num1);
	std::string kuohao_num2 = KuoHao(num2);
	std::string kuohao_result = KuoHao(result);
	//输出
	cout << "计算结果为: " << kuohao_num1 << FuHao << kuohao_num2 << "=" << kuohao_result << endl;
	return 0;
}