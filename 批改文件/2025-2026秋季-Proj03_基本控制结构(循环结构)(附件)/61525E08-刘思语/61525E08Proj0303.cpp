#include<iostream>
using namespace std;
int main() {
	int i=0,j=0,min=0,m2=0;
	cout << "Enter an integer<=0,using 1 to stop:";
	cin >> i;
	min = i;
	m2 = i;
	while (i <= 0) {
		cout << "Enter an integer <= 0, using 1 to stop :";
		cin >> i;
		++j;
		if (i == 1) {
			break;
		}
		if (i < min) {
			m2 = min;
			min = i;
		}
		else if(i < m2&&i!=min){
			m2 = i;
		}
	}
	cout << "" << j<<"non-positive numbers were entered."<<endl;
	cout << "The smallest number is:" << min << endl;
	cout << "The second smallest number is:" << m2 << endl;
	return 0;
}