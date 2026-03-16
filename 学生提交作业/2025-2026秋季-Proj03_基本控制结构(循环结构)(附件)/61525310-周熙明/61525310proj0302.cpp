#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	char Alphabet;
	cout << "输入大小写拉丁字母:";
	cin >> Alphabet;
	if (Alphabet > 122 || Alphabet < 65 || (Alphabet < 97 && Alphabet>90))
		cout << "不合法输入";
	else if (Alphabet >= 97 && Alphabet <= 122)//通过判断大小方式判断大小写
		Alphabet = Alphabet - 32;//通过对小写减32切换大写
	int n;//记录最高序号
	n = Alphabet - 64;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j < 2 * (n - i) + 1; j++)
			cout << " ";
		for (int k = 1; k <= i; k++) {//将ABCD分别记作1234的排序，则i为输入字母的序号，让k从表示A的1递增，使得各行分别为ABC......并最后输出输入的字母并停止。
			cout.put(64 + i);
			cout << "   ";
		}
		cout << endl;
	}
	n--;
	for (int i = n; i >= 1; i--) {//反向操作i使其反向输出ABCD
		for (int j = 1; j < 2 * (n - i) + 3; j++)
			cout << " ";
		for (int k = 1; k <= i; k++) {
			cout.put(64 + i);
			cout << "   ";
		}
		cout << endl;
	}
}