#include <iostream>
using namespace std;
int main() {
    const int n = 5;
    float sum = 0;
    cout << "(Here is your prompt)\n";
    for (int i = 0; i < n; i++) {
        float a;
        cin >> a;
        sum += a;
    }
    float avg = sum / n;
    cout << "Average score: " << avg << endl;
    return 0;
}