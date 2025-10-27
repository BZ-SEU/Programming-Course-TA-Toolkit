#include <iostream> 
using namespace std;

int main()
{
	int x, y = 114514;//这里y不赋值会报错
	cout << "Input x,y:";
	cin >> x, y;
	if (x > y)
		cout << "The second integer is smaller, with a value of " << y << endl;
	else
		cout << "The first interger is smaller, with a value of " << x << endl;
	return 0;
}