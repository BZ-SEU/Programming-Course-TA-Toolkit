#include <iostream>
using namespace std;
//define a class of fraction
class Fraction {
private:
	int Numerator;;
	int Denominator;
	int abs(int x) {
		return x < 0 ? -x : x;
	}
	int gcd(int a, int b) {
		a = abs(a);
		b = abs(b);
		while(b!= 0) {
			int temp = b;
			b = a % b;
			a = temp;
		}
		return a;
	}
	void simplify() {
		if (Denominator == 0) {
			cout << "Denominator cannot be zero!" << endl;
		}
		int g = gcd(Numerator, Denominator);
		Numerator /= g;
		Denominator /= g;
		if(Denominator < 0) {
			Denominator = -Denominator;
			Numerator = -Numerator;
		}
	}
public:
	Fraction(int num = 0, int den = 1) : Numerator(num), Denominator(den) {
		simplify();
	}
	void Print() {
		cout << Numerator << "/" << Denominator ;
	}
	void SetNumerator(int num) {
		Numerator = num;
		simplify();
	}
	void SetDenominator(int num) {
		if (num == 0) {
			cout << "Denominator cannot be zero!" << endl;
			return;
		}
		Denominator = num;
		simplify();
	}
	int GetNumerator() {
		return Numerator;
	}
	int GetDenominator() {
		return Denominator;
	}
	Fraction operator+(const Fraction& f) {
		return Fraction(Numerator * f.Denominator + f.Numerator * Denominator, Denominator * f.Denominator);
	}
	Fraction& operator=(const Fraction& f) {
		Numerator = f.Numerator;
		Denominator = f.Denominator;
		return *this;
	}
	bool operator==(const Fraction& f) {
		return (Numerator == f.Numerator) && (Denominator == f.Denominator);
	}
	double ToDouble() {
		return static_cast<double>(Numerator) / Denominator;
	}
};
bool IsZero(double num) {
	if (num < 1e-6 && num > -1e-6) {
		return true;
	}
	return false;
}
int main() {
	Fraction Unit(1, 1),Fp(1,1),Fq(1,1),Fr(1,1),Fs(1,1);
	int Counter = 0;
	cout << "Finding all integer solutions of 1/p + 1/q + 1/r + 1/s = 1 where p <= q <= r <= s" << endl;
	for (int p = 2; p <= 4; p++) {
		for (int q = p;!IsZero((1.0f - (1.0f / (double)p))) && q <=1+ 3.0f / (1.0f - (1.0f / (double)p)); q++) {
			for (int r = q;!IsZero((1.0f - (1.0f / (double)p) - (1.0f / (double)q)))&& r <=1+ 2.0f / (1.0f - (1.0f / (double)p) - (1.0f / (double)q)); r++) {
				for (int s = r; !IsZero(1.0f - (1.0f / (double)p) - (1.0f / (double)q) - (1.0f / (double)r))&& s <=1+ 1.0f / (1.0f - (1.0f / (double)p) - (1.0f / (double)q) - (1.0f / (double)r)); s++) {
					Fp.SetDenominator(p);
					Fq.SetDenominator(q);
					Fr.SetDenominator(r);
					Fs.SetDenominator(s);
					if((Unit == (Fp + Fq + Fr + Fs))) {
						cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
						Counter++;
					}
				}
			}
		}
	}
	cout << Counter << " integer solutions" << endl;
	return 0;
	//I test each number in domain one by one.The domain ensures efficiency.
	//To ensure accuracy,I use fraction class to do the calculation instead of floating point number.
}