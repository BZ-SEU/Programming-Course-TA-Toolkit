#include <iostream>
using namespace std;

int main() {
    int a, b, c;
    cout << "Enter three integers: ";
    cin >> a >> b >> c;      //输入整数
    if (a == b && b == c) {
        cout << "all three numbers are equal" << endl;
    }
    else if (a == b) {
        cout << "all three numbers are equal" << endl;      //？  输出信息错误
    }
    else if (a == c) {
        cout << "first and third numbers are equal" << endl;
    }
    else if (b == c) {
        cout << "second and third numbers are equal" << endl;
    }
    else {
        cout << "all three numbers are distinct" << endl;
    }

    return 0;
}