#include <cmath>
#include <iostream>
int main() {
    // const double PI = 3.1415926535;
    const double PI = std::acos(-1);
    const double density = 7.8;
    double r;
    std::cin >> r;
    double S = 4 * PI * r * r, V = 4.0 / 3 * PI * r * r * r, m = V * density;
    std::cout << "Radius r: " << r << "\nBall surface area: " << S
              << "\nBall volume: " << V << "\nBall mass: " << m << "\n";
    return 0;
}