//对于Proj0301的进一步拓展
//这个输出我怎么也没办法让“/”上下对齐....
//没有发现溢出欸
#include <iostream>
#include <iomanip>
using namespace std;

unsigned long long gcd(unsigned long long a, unsigned long long b) {//自己写一个gcd函数求最大公约数吧...不知道为啥加了<numeric>还是没找到std::gcd()
	while (b != 0) {
		unsigned long long temp = b;
		b = a % b;
		a = temp;
	}
	return a;//欧几里得算法
}

int main() {
	unsigned long long x0{ 1 }, x1{ 2 }, x2{ 3 }, divide, result1{ 2 }, result0{ 1 };
	int count{ 1 };
	for (int i = 1; i <= 18; i++) {
		//先输出上一次成果
		divide = gcd(result1, result0);//找出最大公因数divide
		cout << setw(24);
		cout << result1 / divide << "/" << result0 / divide;
		if (!(count % 2))		cout << endl;//count =2n,换行
		count++;
		//开始递归下一次
		x2 = x1 + x0;//下一次的分子（暂存
		x0 = x1;//下一次的分母
		x1 = x2;//下一次的分子（正式
		//计算分式和
		result1 = result1 * x0 + result0 * x1;
		result0 *= x0;//即A/B + C/D=AD+BC/BD
	}
	return 0;
}