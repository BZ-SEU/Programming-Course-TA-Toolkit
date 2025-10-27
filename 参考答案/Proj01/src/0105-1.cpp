#include <iostream>
using namespace std;
int main() {
    // You may give variables meaningful names.
    int a, b, c, d, e; // float/double is OK
    cout << "(Here is your prompt)\n";
    cin >> a >> b >> c >> d >> e;
    float avg = (a + b + c + d + e) / 5.0f; // Average should not be integer
    cout << "Average score: " << avg << endl;
    return 0;
}