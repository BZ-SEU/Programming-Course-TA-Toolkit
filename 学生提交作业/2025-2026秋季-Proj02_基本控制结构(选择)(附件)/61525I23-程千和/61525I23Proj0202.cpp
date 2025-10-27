#include <iostream>
#include <cmath>
#include <string>
bool approximatelyEqual(double a, double b, double epsilon = 0.1) {
	return std::fabs(a - b) < epsilon;
}
int main() {
	using namespace std;
	double x, y;
	cout << "ÊäÈë x,y£º";
	cin >> x >> y;
	double r = sqrt(x * x + y * y);
	double theta = atan2(y, x)*180.0f/3.14f;
	string quadrant;
	if(x==0 && y==0){
		quadrant = "Origin";
	}
	else if (approximatelyEqual(theta,0) || approximatelyEqual(theta,180)|| approximatelyEqual(theta,-180)) {
		quadrant = "X axis";
	}
	else if (approximatelyEqual(theta, 90) || approximatelyEqual(theta, -90)) {
		quadrant = "Y axis";
	}
	else if (theta < -90) {
		quadrant = "Third quadrant";
	}
	else if (theta < 0) {
		quadrant = "Fourth quadrant";
	}
	else if (theta < 90) {
		quadrant = "First quadrant";
	}
	else {
		quadrant = "Second quadrant";
	}
	cout << "¼«×ø±ê£¨" << r << "," << theta << "£©\t" << "@" << quadrant;
	return 0;
}