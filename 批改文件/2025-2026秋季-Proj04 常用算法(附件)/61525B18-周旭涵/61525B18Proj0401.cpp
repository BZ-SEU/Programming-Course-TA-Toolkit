#include<iostream>
#include<fstream>
#include<iomanip>
#include<cmath>
using namespace std;
int main()
{
	int arr[1000];  //？ 无效定义数组
	ofstream ofile("res.txt");
	if (!ofile)
	{
		std::cout << "创建文件失败" << endl;
		return 0;
	}

	int sum = 0;
	const int max = 1000;
	int arr1[max + 1], arr2[max+1];
	for (int i = 0; i < max + 1;i++)
	{
		arr1[i] = 1;
	}
	arr1[0] = arr1[1] = 0;
	for (int i = 2; i * i < max + 1; i++)
	{
		for (int j = i * i; j < max + 1; j += i)
		{
			arr1[j] = 0;
		}
	}
	for (int x = 0; x < max + 1; x++)
	{
		if (arr1[x] == 1)
		{
			arr2[sum++] = x;
		}
	}
	int sum2 = 0;
	int arr3[1000];
	int z = 0;
	for (int i = 0; i < sum; i++)
	{
		int y = 0;
		int temp = arr2[i];
		do
		{
			y = y * 10 + temp % 10;
			temp /= 10;
		} while (temp > 0);
		for (int j = 0; j < sum; j++)
		{
			if (y == arr2[j])
			{
				arr3[z++] = y;
				sum2++;
				break;
			}
		}
	}
	cout << "方程的根为" << endl;		//？ 不是解方程呀？
	for (int i = 0; i < z; i++)
	{
		cout << arr3[i] << setw(4);
		ofile << arr3[i] << setw(4);
	}
	std::cout <<sum2 << endl;		//？ 换行再输出统计信息
	ofile << sum2;
	ofile.close();
	system("pause");
	return 0;
}
