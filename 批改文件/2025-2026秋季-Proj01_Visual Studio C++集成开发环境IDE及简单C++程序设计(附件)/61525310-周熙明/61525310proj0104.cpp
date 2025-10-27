#include<iostream>
using namespace std;

int main()
{
	int x, y;
	cout << "Inputx,y:";
	cin >> x >> y;
	if (x > y)
		cout << "The second integer is smaller,with a value of " << y << endl; // 在这里增加了空格，使输出更好看，很好
	else
		cout << "The first integer is smaller,with a value of " << x << endl;
	return 0;
}