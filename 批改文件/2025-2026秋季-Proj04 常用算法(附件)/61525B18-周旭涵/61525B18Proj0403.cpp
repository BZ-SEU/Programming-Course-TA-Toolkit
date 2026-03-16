#include<iostream>
using namespace std;
int main()
{
	int p, q, r, s;			//?  重复定义
	int sum = 0;
	for (int p = 2; p <= 4; p++)
	{
		for (int q = p; q < 3 / (1 - 1 / p)+1; q++)		//？ 整除问题！
		{
			for (int r = p; r < 2 / (1 - 1 / p - 1 / q)+1; r++)		//？ 整除问题！
			{
				s = 1 / (1 - 1 / p - 1 / q - 1 / r);
				cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
				sum += 1;
			}
		}
	}
	cout << sum << "  integer solutions" << endl;
	system("pause");
	return 0;
}
//先区间确定后区间不定以提高效率和准确度，每一个约束都考虑提高正确性，