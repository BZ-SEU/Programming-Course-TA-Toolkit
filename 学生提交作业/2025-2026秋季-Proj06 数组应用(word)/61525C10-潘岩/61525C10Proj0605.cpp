#include<iostream>
#include<fstream>
#include<cmath>
#include<queue>
using namespace std;
struct dot_positon
{
	double x, y, z;
};
double dis(dot_positon a, dot_positon b)
{
	return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z));
}
int main()
{
	ifstream ifile;
	ifile.open("Jerry.in");
	if (!ifile)
	{
		cout << "file open error!" << endl;
		return 1;
	}
	int cnt;
	ifile >> cnt;
	for (int i = 1; i <= cnt; i++)
	{
		int n;
		double h, r;
		dot_positon point[10000];
		ifile >> n >> h >> r;
		for (int i = 0; i < n; i++)
		{
			ifile >> point[i].x >> point[i].y >> point[i].z;
		}
		vector<int> isConnect[10000];
		//使用bfs来解决
		queue<int> bfs;
		for (int i = 0; i < n; i++) //将可以到达的点连接
		{
			for (int j = i + 1; j < n; j++)
			{
				double d = dis(point[i], point[j]);
				if (d <= 2 * r) {
					isConnect[i].push_back(j);
					isConnect[j].push_back(i);
				}
			}
		}
		bool isvisit[10000];//判断是否入队
		bool end[10000]; //判断是否达到终点
		for (int i = 0; i < n; i++) {
			isvisit[i] = false;
			end[i] = false;
		}
		for (int i = 0; i < n; i++)
		{
			if (point[i].z <= r) { //将与下表面相交或相切的入队
				bfs.push(i);
				isvisit[i] = true;
			}
			if (point[i].z + r >= h) { //将与上表面相切或相交的记录
				end[i] = true;
			}
		}
		//开始bfs
		bool isSuccess = false;
		while (!bfs.empty())
		{
			int now = bfs.front();
			if (end[now]) {
				isSuccess = true;
				break;
			}
			bfs.pop();
			for (auto it = isConnect[now].begin(); it != isConnect[now].end(); it++) //向外扩展
			{
				if (!isvisit[*it]) {
					if (end[*it]) { //判断是否到达终点
						isSuccess = true;
						break;
					}
					bfs.push(*it);
				}
			}

		}
		if (isSuccess) cout << "Yes" << endl;
		else cout << "No" << endl;
	}
	ifile.close();
	return 0;
}