//我不感谢人类(写疯了
//尝试用英语写下备注lol
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <set>

using namespace std;

//transfer "a" to string(with 0)
string toNoDigitString(int n, int a) {
	string temp = to_string(a);
	while (temp.size() < n) {
		temp = "0" + temp;
	}
	return temp;
}

//change digit
char transformDigit(char digit, int operation) {
	int num = digit - '0';
	if (operation == 1) {// + 1
		return (num == 9 ? '0' : '0' + num + 1);
	}
	else {
		if (operation == 2) {// - 1
			return (num == 0 ? '9' : '0' + num - 1);
		}
		else {// unchange
			return digit;
		}
	}
}

int main() {
	ifstream input("data.txt");
	ofstream output("password.txt");
	//open file successfully?
	if (!input) { cout << "File open error!\n"; return 1; }
	//read file
	int n, a, k;
	input >> n >> a >> k;
	string original = toNoDigitString(n, a);
	set<int> password;//omg CSDN NB!
	cout << "原密码: " << original << endl;

	//prepare to caculate operation
	vector<int> possibility(n + 1, 1);// not (n, 1)		//? 就是为了计算 3的n次方？  pow(3,n) ,或递推，循环实现
	for (int i = 1; i <= n; i++) {
		possibility[i] = 3 * possibility[i - 1];
	}
	int total_possibility = possibility[n];
	cout << "总状态数: " << total_possibility << endl;

	//start
	for (int state = 0; state < total_possibility; state++) {
		//10-binary --> 3-binary -->every digit == operation
		string current = original;
		int changeCount = 0;
		// 将state看作一个三进制数
		// state的每一位表示对应位置的变化操作
		// 0: 不变, 1: 加1, 2: 减1
		int temp_state = state;
		for (int i = 0; i < n; i++) {//10-binary --> 3-binary
			int operation = temp_state % 3;
			temp_state /= 3;

			if (operation != 0) {//change digit
				changeCount++;
				current[i] = transformDigit(current[i], operation);
			}
		}
		if (changeCount <= k) {
			int temp = stoi(current);//字符串转整数，自动去除前导0
			password.insert(temp);//用set自动去重排序!
			// 调试输出
			//cout << "state= " << state << ", changes= " << changeCount << ", result= " << current << " -> " << temp << endl;
		}
	}
	//output
	for (int pwd : password) {//wc还有这种语法
		cout << pwd << endl;
		output << pwd << endl;
	}
	input.close();
	output.close();

	return 0;
}
//这个遍写遍学写了近2h...