#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
using namespace std;

class Face
{
private:
	int z;
	bool cross = false;
public:
	Face(int z) { this->z = z; }

	void setCross() { this->cross = true; }
	int getZ() { return this->z; }
	bool getCross() { return this->cross; }
};

class Sphere
{
private:
	int x;
	int y;
	int z;
	int cross = 0;
public:
	static int r;
	Sphere(int x, int y, int z)
	{
		this->x = x;
		this->y = y;
		this->z = z;
	}

	void hasCrossWithFace(Face & f)
	{
		if (fabs(f.getZ() - this->z) <= this->r)
		{
			this->cross++;
			f.setCross();
		}
	}

	void addCross() { this->cross++; }

	int getX() { return this->x; }
	int getY() { return this->y; }
	int getZ() { return this->z; }
	int getR() { return this->r; }
	int getCross() { return this->cross; }
};

int Sphere::r = 0;

void haveCrossPoint(Sphere& s1, Sphere& s2);


int main()
{
	// 1. 初始化文件读取
	ifstream ifile("Jerry3.in");
	if (!ifile)
	{
		cout << "文件读取失败" << endl;
		return 1;
	}

	// 2. 读入数据组数
	int T;
	ifile >> T;

	// 3. 每组数据的处理
	for (int count1 = 1; count1 <= T; count1++)
	{
		// 3.1 读取相应的球数，上下表面距离，球半径
		int n, h, r;
		ifile >> n >> h >> r;
		Sphere::r = r;
		Face f1(0);
		Face f2(h);

		// 3.2 读取球信息
		vector<Sphere> spheres;

		for (int count2 = 1; count2 <= n; count2++)
		{
			int x, y, z;
			ifile >> x >> y >> z;
			spheres.push_back(Sphere(x, y, z));
		}

		// 3.3 遍历所有的圆的信息
		for (vector<Sphere>::iterator iter1 = spheres.begin(); iter1 != spheres.end(); iter1++)
		{
			for (vector<Sphere>::iterator iter2 = iter1 + 1; iter2 != spheres.end(); iter2++)
			{
				haveCrossPoint(*iter1, *iter2);
			}
			(*iter1).hasCrossWithFace(f1);
			(*iter1).hasCrossWithFace(f2);
		}

		bool is_linked = false;
		for (vector<Sphere>::iterator iter = spheres.begin(); iter != spheres.end(); iter++)
		{
			if ((*iter).getCross() < 2)
			{
				is_linked = false;
				break;
			}
			is_linked = true;
		}

		if (f1.getCross() && f2.getCross() && is_linked)
		{
			cout << "Yes" << endl;
		}
		else
		{
			cout << "No" << endl;
		}
	}
}

void haveCrossPoint(Sphere& s1, Sphere& s2)
{
	if (4 * Sphere::r * Sphere::r >= (s1.getX() - s2.getX()) * (s1.getX() - s2.getX())
		+ (s1.getY() - s2.getY()) * (s1.getY() - s2.getY())
		+ (s1.getZ() - s2.getZ()) * (s1.getZ() - s2.getZ()))
	{
		s1.addCross();
		s2.addCross();
	}
}