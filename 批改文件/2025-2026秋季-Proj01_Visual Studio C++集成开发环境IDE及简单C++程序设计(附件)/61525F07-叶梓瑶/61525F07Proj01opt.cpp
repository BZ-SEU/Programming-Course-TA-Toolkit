//input and calculate the average score of 5 courses
#include <iostream> 
using namespace std;
int main()
{
	float a,b,c,d,e,aver;
	cout << "Input the score of 5 courses: ";
	cin >> a >> b >> c >> d >> e; 
	aver = (a + b + c + d + e) / 5;
	cout << "The average score of 5 courses is " << aver << endl;
	return 0;
}