#include <iostream>
using namespace std;
struct FunctionParaments
{
	float a;
	float b;
	float c;
	float d;
}Func;
float CalculateFunction(FunctionParaments Funtion,float X) {
	return Funtion.a * X * X * X + Funtion.b * X * X + Funtion.c * X + Funtion.d;
}
bool IsEqual(float a, float b) {
	if (a - b<1e-6 && a - b>-1e-6) {
		return 1;
	}
	else return 0;

}
int main() {
	cout << "please input paraments of the Function";
	cin >> Func.a >> Func.b >> Func.c >> Func.d;
	float Solutions[3];
	float RightLimitX = -9, LeftLimitX = -10,RightLimitY,LeftLimitY,MiddleX,MiddleY;
	for (int index = 0; index < 3; index++) {
		LeftLimitY = CalculateFunction(Func, LeftLimitX);
		RightLimitY = CalculateFunction(Func, RightLimitX);
		if (LeftLimitX > 10) {
			cout << "There are not 3 solutions";
			return 0;
		}
		// on the side of domain
		if (IsEqual(RightLimitY, 0)) {
			Solutions[index] = RightLimitX;
			LeftLimitX = RightLimitX+1;
			RightLimitX += 2;
			continue;
		}
		if (IsEqual(LeftLimitY, 0)) {
			Solutions[index] = LeftLimitX;
			LeftLimitX = RightLimitX;
			RightLimitX += 1;
			continue;
		}
		while (LeftLimitY * RightLimitY > 0) {
			LeftLimitX = RightLimitX;
			RightLimitX += 1;
			LeftLimitY = CalculateFunction(Func, LeftLimitX);
			RightLimitY = CalculateFunction(Func, RightLimitX);
			if (LeftLimitX > 10) {
				cout << "There are not 3 solutions";
				return 0;
			}
		}
		if (IsEqual(LeftLimitY, 0)) {
			Solutions[index] = LeftLimitX;
			LeftLimitX = RightLimitX;
			RightLimitX += 1;
			continue;
		}
		if (IsEqual(RightLimitY, 0)) {
			Solutions[index] = RightLimitX;
			LeftLimitX = RightLimitX+1;
			RightLimitX += 2;
			continue;
		}
		//Dichotomy to raise efficiency
		while(!IsEqual(LeftLimitX, RightLimitX)) {
			MiddleX = (LeftLimitX + RightLimitX) / 2;
			MiddleY = CalculateFunction(Func, MiddleX);
			if (MiddleY * LeftLimitY < 0) {
				RightLimitX = MiddleX;
				RightLimitY = MiddleY;
			}
			else {
				LeftLimitX = MiddleX;
				LeftLimitY = MiddleY;
			}
		}
		Solutions[index] = LeftLimitX;
		LeftLimitX = RightLimitX;
		RightLimitX += 1;////Ignore a unit lenth to raise efficiency
	}
	for (int index = 0; index < 3; index++) {
		cout << Solutions[index] << "\t";
	}
	return 0;
}