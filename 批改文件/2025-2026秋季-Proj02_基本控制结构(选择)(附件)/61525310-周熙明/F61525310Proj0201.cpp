#include<iostream>
int main() {
	using namespace std;
    int A , B , C;
	cout << "Type 3 number,and ouput is the biggest:"<<endl;
	cin >> A >> B >> C;
    if (A > B) {
	    if (A > C)
		    cout << C;
	    else
		    cout << A;
}
    else {
	    if (B > C)
		    cout << B;
	    else
		    cout << C;
}
	return 0
}