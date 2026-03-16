#include <iostream>
#include <stdlib.h>
#include <cmath>
#include <iomanip>
#include <time.h>
using namespace std;
/**
 * @brief 采用rand函数，产生[a,b]间的随机实数
 * @param a 随机数区间下限
 * @param b 随机数区间上限
* @return 生成的随机数
**/
double rnd(double a, double b) { return a + rand() * 1.0 / RAND_MAX * (b - a); }
/**
 * @brief Calculate S(n)
 * @param The parameter n
* @return S(n)
**/
double S(int n) {
	return sin((double)n / 50.0) + 0.1f * rnd(-1, 1);
}
/**
 * @brief Calculate average value
 * @param Xset the arrary stored Xs
 * @param n The parameter n (start index)
 * @param N The number of values for average
* @return The average
**/
double Mean(const double *Xset, int n,int N) {
	double sum = 0;
	for (int i = n; i < n+N; i++) {
		sum += Xset[i];
	}
	return sum / (double)N;
}
/**
 * @brief Calculate variance
 * @param Xset the arrary stored Xs
 * @param n The parameter n (start index)
 * @param N The number of values for variance
* @return The variance
**/
double Variance(const double *Xset, int n, int N){
	double Ssum = 0;
	double Average = Mean(Xset, n, N);
	for (int i = n; i < n + N; i++) {
		Ssum += (Average- Xset[i])* (Average - Xset[i]);
	}
	return Ssum / (double)N;
}
/**
 * @brief Calculate standard deviation
 * @param Xset the arrary stored Xs
 * @param n The parameter n (start index)
 * @param N The number of values for standard deviation
* @return The standard deviation
**/
double StdDeviation(const double* Xset, int n, int N) {
	double Ssum = 0;
	double Average = Mean(Xset, n, N);
	for (int i = n; i < n + N; i++) {
		Ssum += (Average - Xset[i]) * (Average - Xset[i]);
	}
	return sqrt(Ssum / (double)N);
}
/**
 * @brief CreateData
 * @param OriginData the arrary of originData
 * @param FilteredData the arrary of filteredData
* @return void
**/
void CreateData(double* OriginData, double* FilteredData) {
	double Xset[104] = {0};
	Xset[0] = S(0);
	Xset[1] = S(0);
	Xset[2] = S(0);
	Xset[3] = S(0);
	for (int n = 0; n < 100; n++) {
		Xset[n + 4] = S(n);
		OriginData[n] = Xset[n + 4];
		FilteredData[n] = Mean(Xset, n, 5);
	}
}
int main() {
	srand((unsigned int)time(NULL));
	double OriginData[100];
	double FilteredData[100];
	CreateData(OriginData, FilteredData);
	cout << "OriginData :\n";
	for (int i = 0; i < 100; i++) {
		cout << setw(20) << OriginData[i] ;
		if (i % 5 == 4) {
			cout << endl;
		}
	}
	cout << "\nFilteredData :\n";
	for (int i = 0; i < 100; i++) {
		cout << setw(20)<< FilteredData[i];
		if (i % 5 == 4) {
			cout << endl;
		}
	}
	cout << "Average of OriginData:" << Mean(OriginData, 0, 100)<<endl;
	cout << "Average of FilteredData:" << Mean(FilteredData, 0, 100) << endl;
	cout << "Variance of OriginData:" << Variance(OriginData, 0, 100) << endl;
	cout << "Variance of FilteredData:" << Variance(FilteredData, 0, 100) << endl;
	cout << "StdDeviation of OriginData:" << StdDeviation(OriginData, 0, 100) << endl;
	cout << "StdDeviation of FilteredData:" << StdDeviation(FilteredData, 0, 100) << endl;

}