//输入三个数，比较这三个整数的相等情况，输出相等结果
#include <iostream> 
using namespace std;

int main() {
	int a = 0, b = 0, c = 0;//定义三个整数
	cout << "输入三个整数a,b,c：";
	cin >> a >> b >> c ;//输入三个数

	if (a == b and b == c){
		cout << "三个数据都相等";
	}else if (a == b){
		cout << "两个数据相等a=b";
	}else if (a == c) {
		cout << "两个数据相等a=c";
	}else if (b == c) {
		cout << "两个数据相等b=c";
	}else cout << "三个数据互不相等";

	return 0;
}