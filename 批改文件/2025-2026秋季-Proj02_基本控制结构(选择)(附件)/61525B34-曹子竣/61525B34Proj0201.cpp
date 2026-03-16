//输入三个数字，比较相等情况
#include<iostream>
using namespace std;
//三个数比大小
int main()
{
	double a, b, c;
	//提示
	//检测环节
	cout << "请输入三个整数，一定是整数哦" << endl;
	cin >> a >> b >> c;
	if (a != (int)a || b != (int)b || c != (int)c) {
		cout << "你不乖哦" << endl;
	}
	//开始比较
	else {
		if (a == b && a == c && b == c) {
			cout << "这三个数一样大呢！" << endl;
		}
		else if (a == b && a != c) {		//? 可简化逻辑表示： a != c 可省
			cout << "只有第一个和第二个一样大呢" << endl;
		}
		else if (a == c && a != b) {		//?
			cout << "只有第一个和第三个一样大呢" << endl;
		}
		else if (b == c && a != b) {		//?
			cout << "只有第二个和第三个一样大呢" << endl;
		}
		else {
			cout << "这三个数互不相同呢" << endl;
		}
	}


		return 0;
	}