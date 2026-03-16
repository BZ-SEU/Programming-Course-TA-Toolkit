#include<iostream>
#include<fstream>
#include<cmath>
using namespace std;
int main()
{
	ifstream ifile("Jerry_in.txt");
	if (!ifile)
	{
		cout << "打开文件错误" << endl;
		return 1;
	}
	int j = 0;
	ifile >> j;
	int num, height,r;
	ifile >> num >> height >> r;
	int x, y, z;
	int x_, y_, z_;
	bool if_pass = true;
	if (j < 0 || j>1000 || height <= 0 || height > 1e4)//判断数据是否符合合理范围
	{
		cout << "数据超范围，请重试" << endl;
		return 0;
	}
	for (int i = 0; i < j-1; i++)//第一重循环，循环组数
	{
		
		for (int k = 0; k < num-1; k++)//第二重循环，循环当前组的孔洞
		{
			ifile >> x >> y >> z;//当前孔洞的坐标读入
			ifile >> x_ >> y_ >> z_;//下一个孔洞的坐标读入
			if (fabs(x) > 1e4 || fabs(x_) > 1e4 || fabs(y) > 1e4 || fabs(y_) > 1e4 || fabs(z) > 1e4 || fabs(z_) > 1e4)//判断坐标数据是否符合合理范围
			{
				cout << "数据超范围，请重试" << endl;
				return 0;
			}
			if (sqrt((x - x_) * (x - x_) + (y - y_) * (y - y_) + (z - z_) * (z - z_)) > 2 * r)//判断孔洞关系，若相离直接终止当前次循环以加快运行速度
			{
				cout << "No" << endl;
				if_pass = false;
				break;
			}
			x = x_; y = y_; z = z_;
			ifile >> x_ >> y_>>z_;//赋值递推下两个孔洞

		}
		if (if_pass || z_ + r >= height)
		{
			cout << "Yes" << endl;
		}
	}

	system("pause");
	return 0;
}


//在函数开头读取组数作为第一重循环次数，后读取孔洞数目，奶酪高度，半径，让孔洞数目作为第二重循环次数，以此遍历所有组的所有孔洞。
//同时，利用两点间距离公式判断两孔洞是否相交或相切，若是，则进行下一步循环，若否，则输出No并跳出当前循环进入下一个循环。
//最后通过判断if_pass的值和最后一个孔洞是否可以到达顶层来进行最终判断。