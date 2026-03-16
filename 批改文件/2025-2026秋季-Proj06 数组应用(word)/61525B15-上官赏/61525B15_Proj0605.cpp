//并不"顺利"的"胜利"逃亡
//尝试用下BFS?
//我甚至还用了deepseek生成数据测试！能跑！
#include <fstream>
#include <iostream>
#include <vector>
#include <queue>

//结构体：球心
struct Point {
	//计算方便,使用double
	double x;
	double y;
	double z;
	int surface;//是否与表面相连，0:否,1:下表面,2:上表面
};

inline double distance_square(Point p1, Point p2);

bool is_connected_to_surface(Point p1, Point Surface, double r);

bool is_sphere_conneted(Point p1, Point p2, double r);

void get_neighbor(Point p, std::vector<Point> Center, std::vector<int>& Neighbor, double r);

int main() {
	//文件输入
	std::ifstream Jerry;
	Jerry.open("Jerry.txt");
	if (!Jerry.is_open()) {
		std::cout << "读取文件失败!请检查文件是否正确输入!" << std::endl;
		return -1;
	}

	//输入组数T
	int T;
	Jerry >> T;


	//循环依次读取并求解
	for (int i = 1; i <= T; i++)
	{
		//读入n h r
		int n, h;//球数量n,高度h
		double r;//半径r
		Jerry >> n >> h >> r;
		//输入检查
		if (n >= 1000 || h >= 1e4 || h <= 0) {
			std::cout << "???你输入的是啥? 约定呢?" << std::endl;
			continue;
		}
		//建模:上顶和下底
		Point Top, Buttom;//top上表面 buttom下表面
		Top.z = static_cast<double>(h);//z坐标为h
		Buttom.z = 0;//z坐标为0

		//根据n循环读取每个球心并建模
		std::vector<Point> Center;
		//提前声明空间
		Center.reserve(n);
		//读取
		bool has_top = false, has_buttom = false;//读取时判断输入的点集有没有连到上顶和下底的,防止无解
		bool impossible = false;//这不应该吧(极端情况判定)
		for (int j = 1; j <= n; j++) {
			double x, y, z;
			Jerry >> x >> y >> z;
			//输入检查
			if (fabs(x) >= 1e4 || fabs(y) >= 1e4 || fabs(z) >= 1e4) {
				std::cout << "???你输入的是啥? 约定呢?" << std::endl;
				impossible = true;
				break;
			}
			Center.push_back({ x,y,z });
			//储存到vector里面
			if (is_connected_to_surface(Center[j - 1], Top, r)) {//与上表面相交
				Center[j - 1].surface = 2;
				has_top = true;
			}
			if (is_connected_to_surface(Center[j - 1], Buttom, r)) {//与下表面相交
				if (Center[j - 1].surface == 2) {//极端情况:这个球同时与上下表面相交
					std::cout << "YES" << std::endl;//直接YES输出
					impossible = true;
					break;//跳出取点循环
				}
				Center[j - 1].surface = 1;
				has_buttom = true;
			}
			if (!is_connected_to_surface(Center[j - 1], Buttom, r) && !is_connected_to_surface(Center[j - 1], Top, r))
				Center[j - 1].surface = 0;//与表面不相交
		}
		if (impossible) continue;//如果极端情况发生(球与上下底同时相交),终止该循环
		//开始判断
		if (h > n * r * 2) {//如果高大于所有球数量*直径(即使最优排列也不可能到达顶面)
			std::cout << "NO" << std::endl;
			continue;
		}
		else if (!has_buttom || !has_top) {//如果压根就没有连到表面的点
			std::cout << "NO" << std::endl;
			continue;
		}
		//剩余情况
		//采取BFS
		//1.查找底面点(对于每一个在底面的点依次检索)
		bool found_path = false;//已找到路线(快速退出循环用)

		for (int k = 0; k <= n - 1 && Center[k].surface == 1 && !found_path; k++) {
			//储存是否访问
			std::vector<bool> visited(n, false);
			//储存访问队列
			std::queue<int> list;

			//2.将底面点访问状态初始化
			visited[k] = true;//底部已访问
			list.push(k);//起点入队

			//3.开始search
			while (!list.empty() && !found_path) {//只要队列不是空的就开始检索
				int current = list.front();//取出最前面的节点(如果刚入循环就是底部)
				list.pop();//移除

				if (Center[current].surface == 2)//如果目前检索的点与顶面相交
				{
					std::cout << "YES" << std::endl;
					found_path = true;
					break;
				}

				//3.1找到当前顶点的所有"邻居"
				std::vector<int> Neighbor;
				get_neighbor(Center[current], Center, Neighbor, r);
				//3.2遍历当前节点的所有"邻居"
				for (int neighbor_point : Neighbor) {
					if (!visited[neighbor_point]) {//如果这个邻居没有被访问过
						visited[neighbor_point] = true;//标记为已访问
						list.push(neighbor_point);//加入待访问队列
					}
				}
			}
		}

		if (!found_path) {//没找到路线时返回false
			std::cout << "NO" << std::endl;
		}
	}

	//收"尾"
	Jerry.close();
	return 0;
}

/**
* @brief			计算两点距离的平方(不开方)
* @param p1			点1
* @param p2			点2
* @return			距离^2(double)
**/
inline double distance_square(Point p1, Point p2)
{
	//不开方可以减少误差
	return (p1.x - p1.x) * (p1.x - p1.x) + (p1.y - p1.y) * (p1.y - p1.y) + (p1.z - p2.z) * (p1.z - p2.z);
}

/**
* @brief			计算一个球是否与一个表面相交/切
* @param p1			球心
* @param Surface	表面
* @param r			球半径
* @return			相交/切true,反之false
**/
bool is_connected_to_surface(Point p1, Point Surface, double r) {
	if (Surface.z == 0) {//如果检查的是下表面
		if (p1.z - r <= 0) {//如果球上最低点低于下表面
			return true;
		}
	}
	else {//如果检查的是上表面
		if (p1.z + r >= Surface.z) {
			return true;
		}
	}
	return false;
}

/**
* @brief			计算一个球是否与另一个球相交/切
* @param p1			球心
* @param p2			另一球球心
* @param r			球半径
* @return			相交/切true,反之false
**/
bool is_sphere_conneted(Point p1, Point p2, double r) {
	if (distance_square(p1, p2) <= 2 * r * r * 2) {//圆心距^2小于半径和^2
		return true;
	}
	else return false;
}

/**
* @brief			获取一个球心的"邻居"(相连球心对应下标)
* @param p			球心
* @param Center[]	球心数组(vector)
* @param Neighbor[]	储存下标并返回的邻居数组(vector)
* @param r			球半径
**/
void get_neighbor(Point p, std::vector<Point> Center, std::vector<int>& Neighbor, double r)
{
	size_t n = Center.size();
	for (int i = 0; i <= n - 1; i++) {//遍历
		if (is_sphere_conneted(p, Center[i], r) && distance_square(p, Center[i]) != 0) {//如果该球心不是p,且球相交
			Neighbor.push_back(i);
		}
	}
}