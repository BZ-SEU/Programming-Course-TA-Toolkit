#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
double rnd(double a, double b) {
    return a + (b - a) * (rand() / (double)RAND_MAX);
}
double f(double x) {
    return atan(x) + exp(x);
}
double Solve(double eps) {
    double up = 0, down = -1;  
    double root = rnd(down, up);
    while (fabs(f(root)) > eps) {
        root = rnd(down, up);
    }
    return root;
}

int main() {
    srand((unsigned int)time(0));
    double x = Solve(1e-4);
    std::cout << "The solution to the equation is: " << x << std::endl;
    return 0;
}
