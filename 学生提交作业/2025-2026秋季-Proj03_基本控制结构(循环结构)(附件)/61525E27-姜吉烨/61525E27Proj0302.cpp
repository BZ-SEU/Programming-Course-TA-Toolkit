#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	char letter;
	//利用ASCALL码实现字母的大小写的切换
	cout << "请输入一个字母：";
	cin >> letter;
	if (letter >= 'a'&&letter<='z') {
		letter = letter - 32;
	}
	if (letter < 'A' || letter>'z') {
		cout << "请输入正确的字母";
		return 0;
	}
	//输出上半部分
	int top = letter - 'A'+1;                                   //计算出全部的行数
	for (int i = 0; i < top; i++) {
		char letter_now = 'A' + i;                              //利用循环得到每一行的字母
		for (int j = 0; j < top - i ; j++) {
			cout << " ";                                        //根据每行所在的位置来输出空格实现居中，最上面的空格最多，往下每行的输出次数依次减少
		}
		for (int k = 0; k < i + 1; k++) {                       //同样根据行数来决定输出字母的次数
			cout << letter_now << " ";
		}
		cout << endl;
	}
	//输出下半部分
	for (int i = top-1; i >0; i--) {                           //下方的次数就与上方的相反，并且依次减少，但是下方的输出应该比上方的少一行
		char letter_now = 'A' + i-1;
		for (int j = 0; j < top - i+1 ; j++) {
			cout << " ";
		}
		for (int k = 0; k < i; k++) {
			cout << letter_now << " ";
		}
		
		cout << endl;
	}
}