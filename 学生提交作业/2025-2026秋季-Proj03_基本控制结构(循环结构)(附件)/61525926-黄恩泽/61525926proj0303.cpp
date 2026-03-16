#include <iostream>
#include <vector>
using namespace std;

int main() {
	vector<int>numbers;
	int num = 2, t = 0, i = 0, n;
	while (num != 1) {
		cout << "Enter an integer <=0,use 1 to stop:";
		cin >> num;
		if (num <= 0) {
			numbers.push_back(num);              // 添加到数组末尾
			if (num < t) {
				i = t;
				t = num;
			}
			else {
				if (num < i)
					i = num;
			}
		}
		else {
			continue;
		}

	}
	n = numbers.size();
	if (num == 1) {
		cout << n << " non-positive numbers were entered." << endl;
		cout << "The smallest number is " << t << endl;
		cout << "The second smallest number is " << i << endl;
	}

	return 0;
}