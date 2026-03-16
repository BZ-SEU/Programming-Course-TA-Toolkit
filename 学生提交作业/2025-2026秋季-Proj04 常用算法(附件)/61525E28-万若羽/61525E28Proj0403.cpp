#include <iostream>
#include <cmath>
using namespace std;
int main() {
    int count = 0;
    for (int p = 2; p <= 4; ++p) {
        double q_max = 3.0 / (2.0 - 1.0 / p);
        for (int q = p; q <= floor(q_max); ++q) {
            double r_max = 1.0 / (1.0 - 1.0 / p - 1.0 / q);
            for (int r = q; r <= floor(r_max); ++r) {
                double denominator = 1.0 - 1.0 / p - 1.0 / q - 1.0 / r;
                if (denominator <= 0) continue;
                double s = 1.0 / denominator;
                if (fabs(s - floor(s)) < 1e-6 && s >= r) {
                    cout << "solution: (" << p << ", " << q << ", " << r << ", " << (int)s << ")" << endl;
                    count++;
                }
            }
        }
    }
    cout << count << " integer solutions" << endl;
    return 0;
}

