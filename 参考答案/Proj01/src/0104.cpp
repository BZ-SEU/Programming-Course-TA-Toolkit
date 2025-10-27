#include <iostream>
using namespace std; // It is not recommended to write this though
int main() {
    int x, y; // Define two integers
    cout << "Input x, y:";
    cin >> x >> y; // Input two integers from the keyboard
    if (x > y)
        cout << "The second integer is smaller, with a value of " << y << endl;
    else
        cout << "The first integer is smaller, with a value of " << x << endl;
    return 0;
}