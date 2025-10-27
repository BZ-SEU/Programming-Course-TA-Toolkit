#include<iostream>
using namespace std;
int main() {
    double arr[5];
	double averange = 0;
	for (int i = 0;i<5;i++) {
		cout << "请输入第" << i + 1 << "位同学的分数" << endl;
		cin >> arr[i];
		averange += arr[i] / 5;			//！ 应在循环外，计算一次即可
	    }								//!  缩进问题
	cout << "班级平均值是" << averange<< endl;
	return 0;
}

	
