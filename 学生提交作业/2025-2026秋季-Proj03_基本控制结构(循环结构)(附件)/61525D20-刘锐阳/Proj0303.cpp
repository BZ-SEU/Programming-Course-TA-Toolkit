#include<iostream>
using namespace std;
int main() {
	int count=0,num, min=0, smin=0;
	for (;;) {
		cout << "Enter an integer<=0,use 1 to stop:";
		cin >> num;
		if (num==1){//循环终止
			if (count == 0) {
				cout << "No non-positive numbers were entered." << endl;
				break;
			}
		    if (count == 1) {
				cout << "1 non-positive number was entered." << endl;
				cout << "The smallest number is " << min << endl;
				break;
			}
			if (count > 1) {
				cout << count << " non-positive numbers were entered," << endl;
				cout << "The smallest number is " << min << endl;
				cout << "The second smallest number is " << smin << endl;
				break;
				}
		}
		if (num > 1)continue;//中断本次循环
		if (num <=0){
			count = count + 1;
			if (num < min && count>1) {
				smin = min;
				min = num;
			}
			if (num < min && count == 1) {
				min = num;
			}
			if (num > min && num > smin) {
				continue;
			}
			if (num > min && num < smin) {
				smin = num;
			}
		}
	}
	return 0;
}


