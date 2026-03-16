#include <iostream>
#include <cmath>
#include <fstream>
using namespace std;

int main()
{
	double h = 0, r = 0, T = 0, n = 0, x[100] = {}, y[100] = {}, z[100] = {}, delta_x = 0, delta_y = 0, delta_z = 0, square_dist = 0, max_delta_z = 0;
	ifstream ifile("Jerry.txt");
	if (!ifile)
	{
		cout << "File could not be opened" << endl;
		return 1;
	}
	ifile >> T;
	for (int iter = 0; iter < T; iter++)
	{

		ifile >> n >> h >> r;
		for (int count = 0; count < n; count++)
		{
			ifile >> x[count] >> y[count] >> z[count];
		}
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < i; j++)
			{
				delta_x = fabs(x[i] - x[j]);
				delta_y = fabs(y[i] - y[j]);
				delta_z = fabs(z[i] - z[j]);
				square_dist = delta_x * delta_x + delta_y * delta_y + delta_z * delta_z;
				if (square_dist < 4 * r * r)
				{
					max_delta_z = delta_z;
				}
			}
		}
		if (max_delta_z + 2 * r < h)
		{
			cout << "NO" << endl;
			return 0;
		}
		else
		{
			cout << "YES" << endl;
		}
	}
}