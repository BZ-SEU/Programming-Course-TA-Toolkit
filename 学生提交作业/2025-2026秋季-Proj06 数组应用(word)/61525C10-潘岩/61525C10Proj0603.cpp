#include<iostream>
#include<cstdlib> 
#include<ctime>
#include<cmath>
#include<queue>
using namespace std;
class signal {
private:
	double arr[1000];
	int size;
	queue<double> cal;
	double rnd(double a, double b) { return a + rand() * 1.0 / RAND_MAX * (b - a); }
	/**
	* @brief 采用sqrt_new函数，产生num的平方根
	* @param num 待求数
	* @return 返回平方根
	**/
	double sqrt_new(double num) {
		double precision = 1e-8;
		// 特殊值处理：0的平方根是0
		if (num == 0) {
			return 0.0;
		}

		double x = num / 2.0;
		// 迭代直到满足精度
		while (fabs(x * x - num) > precision) {
			x = (x + num / x) / 2.0;
		}
		return x;
	}

public:
	/**
	* @brief 生成给定大小的数据
	**/
	void CreateData()
	{
		double sum=0;
		for (int i = 1; i <= 5; i++)
		{
			double num = 0.1 * rnd(-1, 1) + sin(0);
			sum += num;
			cal.push(num);
		}
		arr[0] = sum / 5;
		for (int i = 1; i < size; i++)
		{
			double num = 0.1 * rnd(-1, 1) + sin(i * 1.0 / 50);
			sum += num;
			double c = cal.front();
			sum -= c;
			cal.pop();
			cal.push(num);
			arr[i] = sum / 5;
		}
	}

	/**
	* @brief 求平均数
	**/
	double mean()
	{
		double sum = 0;
		for (int i = 0; i < size; i++) sum += arr[i];
		return sum / size;
	}
	/**
	* @brief 求方差
	**/
	double Variance()
	{
		double sum = 0, aver = mean();
		for (int i = 0; i < size; i++) sum += (arr[i] - aver) * (arr[i] - aver);
		return sum / (size - 1);
	}
	/**
	* @brief 求标准差
	**/
	double StdDeviation()
	{
		double n = Variance();
		return sqrt_new(n);
	}
	/**
	* @brief 输入数据数量
	**/
	void input(int n)
	{
		size = n;
	}
	/**
	* @brief 打印[a,b]的数据 10个一行
	* @param a 第a个数
	* @param b 第b个数
	**/
	void print_data(int a,int b)
	{
		int cnt = 0;
		for (int i = a-1; i <= b-1; i++)
		{
			cnt++;
			cout << arr[i] << " ";
			if (cnt % 10 == 0) cout << endl;
		}
	}
};

int main()
{
	signal test;
	srand(static_cast<unsigned int>(time(nullptr)));
	int n;
	cout << "输入生成数据数量：";
	cin >> n;
	test.input(n);
	test.CreateData();
	cout << "数据为：";
	test.print_data(1, 100);
	cout << endl;
	cout << "平均数：" << test.mean() << endl;
	cout << "方差：" << test.Variance() << endl;
	cout << "标准差：" << test.StdDeviation() << endl;
	return 0;
}